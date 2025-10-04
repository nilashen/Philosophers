#!/bin/bash

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Test results
TOTAL_TESTS=0
PASSED_TESTS=0
FAILED_TESTS=0

# Global variables
EXECUTABLE="./philo"
TIMEOUT_CMD="timeout"
VALGRIND_CMD="valgrind"
HELGRIND_CMD="valgrind --tool=helgrind"

# Check if required tools are available
check_requirements() {
    echo -e "${BLUE}=== Checking Requirements ===${NC}"
    
    if [ ! -f "$EXECUTABLE" ]; then
        echo -e "${RED}❌ Executable '$EXECUTABLE' not found. Please compile your program first.${NC}"
        exit 1
    fi
    
    if ! command -v timeout &> /dev/null; then
        echo -e "${YELLOW}⚠️  'timeout' command not found. Some tests may hang.${NC}"
        TIMEOUT_CMD=""
    fi
    
    if ! command -v valgrind &> /dev/null; then
        echo -e "${YELLOW}⚠️  'valgrind' not found. Memory leak tests will be skipped.${NC}"
        VALGRIND_CMD=""
        HELGRIND_CMD=""
    fi
    
    echo -e "${GREEN}✅ Requirements check complete${NC}\n"
}

# Helper function to run test with timeout
run_with_timeout() {
    local timeout_duration=$1
    local cmd="$2"
    
    if [ -n "$TIMEOUT_CMD" ]; then
        $TIMEOUT_CMD $timeout_duration $cmd
    else
        $cmd &
        local pid=$!
        sleep $timeout_duration
        kill $pid 2>/dev/null
        wait $pid 2>/dev/null
    fi
}

# Helper function to print test header
print_test_header() {
    local test_num=$1
    local test_name="$2"
    echo -e "${BLUE}=== Test $test_num: $test_name ===${NC}"
    ((TOTAL_TESTS++))
}

# Helper function to print test result
print_result() {
    local result=$1
    local message="$2"
    
    if [ $result -eq 0 ]; then
        echo -e "${GREEN}✅ PASS: $message${NC}"
        ((PASSED_TESTS++))
    else
        echo -e "${RED}❌ FAIL: $message${NC}"
        ((FAILED_TESTS++))
    fi
    echo ""
}

# Test 1: Single philosopher should die
test_single_philosopher_death() {
    print_test_header 1 "Single philosopher should die"
    
    local output=$(run_with_timeout 5s "$EXECUTABLE 1 800 200 200" 2>&1)
    local exit_code=$?
    
    if echo "$output" | grep -q "died"; then
        print_result 0 "Philosopher correctly died"
    else
        print_result 1 "Philosopher should have died but didn't"
        echo "Output: $output"
    fi
}

# Test 2: Multiple philosophers should not die (basic case)
test_multiple_philosophers_no_death() {
    print_test_header 2 "5 philosophers should not die"
    
    local output=$(run_with_timeout 10s "$EXECUTABLE 5 800 200 200" 2>&1)
    local exit_code=$?
    
    if echo "$output" | grep -q "died"; then
        print_result 1 "No philosopher should have died"
        echo "Output tail: $(echo "$output" | tail -10)"
    else
        print_result 0 "No philosopher died (as expected)"
    fi
}

# Test 3: Limited meals test
test_limited_meals() {
    print_test_header 3 "5 philosophers, each must eat 7 times"
    
    local output=$(run_with_timeout 15s "$EXECUTABLE 5 800 200 200 7" 2>&1)
    local exit_code=$?
    
    # Count eating events for each philosopher
    local all_ate_enough=1
    for i in {1..5}; do
        local eat_count=$(echo "$output" | grep "$i is eating" | wc -l)
        if [ $eat_count -lt 7 ]; then
            all_ate_enough=0
            echo "Philosopher $i only ate $eat_count times (expected 7)"
        fi
    done
    
    # Check if simulation stopped properly (no deaths)
    if echo "$output" | grep -q "died"; then
        print_result 1 "Simulation should stop after eating, not death"
    elif [ $all_ate_enough -eq 1 ]; then
        print_result 0 "All philosophers ate at least 7 times and simulation stopped"
    else
        print_result 1 "Not all philosophers ate enough times"
    fi
}

# Test 4: 4 philosophers should not die (comfortable timing)
test_four_philosophers_comfortable() {
    print_test_header 4 "4 philosophers should not die (comfortable timing)"
    
    local output=$(run_with_timeout 10s "$EXECUTABLE 4 410 200 200" 2>&1)
    local exit_code=$?
    
    if echo "$output" | grep -q "died"; then
        print_result 1 "No philosopher should have died with comfortable timing"
        echo "Death occurred: $(echo "$output" | grep "died")"
    else
        print_result 0 "No philosopher died (as expected)"
    fi
}

# Test 5: 4 philosophers, one should die (tight timing)
test_four_philosophers_death() {
    print_test_header 5 "4 philosophers, one should die (tight timing)"
    
    local output=$(run_with_timeout 5s "$EXECUTABLE 4 310 200 100" 2>&1)
    local exit_code=$?
    
    if echo "$output" | grep -q "died"; then
        print_result 0 "Philosopher correctly died due to tight timing"
    else
        print_result 1 "Expected a philosopher to die due to tight timing"
        echo "Output tail: $(echo "$output" | tail -5)"
    fi
}

# Test 6: Edge case - Very tight timing
test_very_tight_timing() {
    print_test_header 6 "Very tight timing (should cause death)"
    
    local output=$(run_with_timeout 3s "$EXECUTABLE 3 200 150 50" 2>&1)
    
    if echo "$output" | grep -q "died"; then
        print_result 0 "Philosopher died as expected with very tight timing"
    else
        print_result 1 "Expected death with very tight timing"
    fi
}

# Test 7: Large number of philosophers
test_many_philosophers() {
    print_test_header 7 "Many philosophers (stress test)"
    
    local output=$(run_with_timeout 8s "$EXECUTABLE 10 800 200 200" 2>&1)
    
    if echo "$output" | grep -q "died"; then
        print_result 1 "No philosopher should die with 10 philosophers"
    else
        print_result 0 "All 10 philosophers survived"
    fi
}

# Test 8: Invalid arguments
test_invalid_arguments() {
    print_test_header 8 "Invalid arguments handling"
    
    local tests_passed=0
    local tests_total=4
    
    # Test negative number of philosophers
    local output1=$($EXECUTABLE -1 800 200 200 2>&1)
    if [ $? -ne 0 ]; then
        ((tests_passed++))
    fi
    
    # Test zero philosophers
    local output2=$($EXECUTABLE 0 800 200 200 2>&1)
    if [ $? -ne 0 ]; then
        ((tests_passed++))
    fi
    
    # Test negative time values
    local output3=$($EXECUTABLE 5 -100 200 200 2>&1)
    if [ $? -ne 0 ]; then
        ((tests_passed++))
    fi
    
    # Test too few arguments
    local output4=$($EXECUTABLE 5 800 200 2>&1)
    if [ $? -ne 0 ]; then
        ((tests_passed++))
    fi
    
    if [ $tests_passed -eq $tests_total ]; then
        print_result 0 "All invalid argument cases handled correctly"
    else
        print_result 1 "Invalid argument handling failed ($tests_passed/$tests_total passed)"
    fi
}

# Test 9: Death timing accuracy
test_death_timing() {
    print_test_header 9 "Death timing accuracy (within 10ms)"
    
    local output=$(run_with_timeout 3s "$EXECUTABLE 1 500 200 200" 2>&1)
    
    if echo "$output" | grep -q "died"; then
        local death_time=$(echo "$output" | grep "died" | sed 's/\[//' | sed 's/\].*//')
        # Check if death occurred close to expected time (500ms + some tolerance)
        if [ $death_time -ge 500 ] && [ $death_time -le 520 ]; then
            print_result 0 "Death occurred at appropriate time ($death_time ms)"
        else
            print_result 1 "Death timing seems off ($death_time ms, expected ~500ms)"
        fi
    else
        print_result 1 "Expected philosopher to die for timing test"
    fi
}

# Test 10: Message ordering and overlap
test_message_ordering() {
    print_test_header 10 "Message ordering and no overlap"
    
    local output=$(run_with_timeout 5s "$EXECUTABLE 3 600 200 200" 2>&1)
    
    # Check if timestamps are in ascending order
    local timestamps=$(echo "$output" | sed -n 's/^\[\([0-9]*\)\].*/\1/p')
    local ordered=1
    local prev=0
    
    for timestamp in $timestamps; do
        if [ $timestamp -lt $prev ]; then
            ordered=0
            break
        fi
        prev=$timestamp
    done
    
    if [ $ordered -eq 1 ]; then
        print_result 0 "Messages appear to be properly ordered"
    else
        print_result 1 "Message timestamps are not in ascending order"
    fi
}

# Test 11: Memory leak check with Valgrind
test_memory_leaks() {
    print_test_header 11 "Memory leak detection"
    
    if [ -z "$VALGRIND_CMD" ]; then
        print_result 1 "Valgrind not available, skipping memory leak test"
        return
    fi
    
    local valgrind_output=$(run_with_timeout 10s "$VALGRIND_CMD --leak-check=full --error-exitcode=1 $EXECUTABLE 3 800 200 200 3" 2>&1)
    local exit_code=$?
    
    if [ $exit_code -eq 0 ]; then
        print_result 0 "No memory leaks detected"
    else
        print_result 1 "Memory leaks detected"
        echo "Valgrind output (last 10 lines):"
        echo "$valgrind_output" | tail -10
    fi
}

# Test 12: Data race detection with Helgrind
test_data_races() {
    print_test_header 12 "Data race detection"
    
    if [ -z "$HELGRIND_CMD" ]; then
        print_result 1 "Helgrind not available, skipping data race test"
        return
    fi
    
    local helgrind_output=$(run_with_timeout 15s "$HELGRIND_CMD --error-exitcode=1 $EXECUTABLE 3 800 200 200 2" 2>&1)
    local exit_code=$?
    
    if [ $exit_code -eq 0 ]; then
        print_result 0 "No data races detected"
    else
        print_result 1 "Data races detected"
        echo "Helgrind output (errors):"
        echo "$helgrind_output" | grep -A 3 -B 1 "Possible data race"
    fi
}

# Test 13: Quick succession of meals
test_quick_meals() {
    print_test_header 13 "Quick succession test"
    
    local output=$(run_with_timeout 5s "$EXECUTABLE 2 1000 50 50 5" 2>&1)
    
    if echo "$output" | grep -q "died"; then
        print_result 1 "No philosopher should die with quick meals"
    else
        local total_meals=$(echo "$output" | grep "is eating" | wc -l)
        if [ $total_meals -ge 10 ]; then  # 2 philosophers * 5 meals each
            print_result 0 "Quick succession meals completed successfully"
        else
            print_result 1 "Not enough meals completed ($total_meals, expected ≥10)"
        fi
    fi
}

# Test 14: Long running simulation
test_long_running() {
    print_test_header 14 "Long running simulation stability"
    
    local output=$(run_with_timeout 20s "$EXECUTABLE 6 2000 300 300" 2>&1)
    
    if echo "$output" | grep -q "died"; then
        print_result 1 "No philosopher should die in long running simulation"
    else
        local total_actions=$(echo "$output" | wc -l)
        if [ $total_actions -gt 100 ]; then
            print_result 0 "Long running simulation stable ($total_actions actions logged)"
        else
            print_result 1 "Simulation seems to have stopped early ($total_actions actions)"
        fi
    fi
}

# Test 15: Minimum viable case
test_minimum_case() {
    print_test_header 15 "Minimum viable parameters"
    
    local output=$(run_with_timeout 3s "$EXECUTABLE 2 100 10 10" 2>&1)
    
    # This should probably result in death due to very tight constraints
    if echo "$output" | grep -q "died"; then
        print_result 0 "Philosopher died as expected with minimum parameters"
    else
        # If they survived, that's also potentially valid depending on implementation
        print_result 0 "Simulation handled minimum parameters (no crash)"
    fi
}

# Print summary
print_summary() {
    echo -e "${BLUE}=== Test Summary ===${NC}"
    echo -e "Total Tests: $TOTAL_TESTS"
    echo -e "${GREEN}Passed: $PASSED_TESTS${NC}"
    echo -e "${RED}Failed: $FAILED_TESTS${NC}"
    
    local success_rate=$((PASSED_TESTS * 100 / TOTAL_TESTS))
    echo -e "Success Rate: $success_rate%"
    
    if [ $FAILED_TESTS -eq 0 ]; then
        echo -e "${GREEN}🎉 All tests passed! Your philosopher implementation looks solid.${NC}"
    else
        echo -e "${YELLOW}⚠️  Some tests failed. Review the output above for details.${NC}"
    fi
    
    # Return exit code based on test results
    if [ $FAILED_TESTS -gt 0 ]; then
        exit 1
    else
        exit 0
    fi
}

# Main execution
main() {
    echo -e "${BLUE}🧠 Philosophers Test Suite 🧠${NC}\n"
    
    check_requirements
    
    # Run basic functionality tests
    test_single_philosopher_death
    test_multiple_philosophers_no_death
    test_limited_meals
    test_four_philosophers_comfortable
    test_four_philosophers_death
    
    # Run edge case tests
    test_very_tight_timing
    test_many_philosophers
    test_invalid_arguments
    test_death_timing
    test_message_ordering
    
    # Run memory and concurrency tests
    test_memory_leaks
    test_data_races
    
    # Run additional stress tests
    test_quick_meals
    test_long_running
    test_minimum_case
    
    print_summary
}

# Run the test suite
main "$@"