#define BOOST_TEST_MODULE MyTest
#include <boost/test/unit_test.hpp>
#include "cmdParser.h"
#include <cstring>
#include "cmdParserTestData.h"

namespace utf = boost::unit_test;


BOOST_AUTO_TEST_CASE(test_basic_string_with_command)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_BASIC_STRING_WITH_COMMAND, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_BASIC_STRING, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_1, result[0]);
    BOOST_CHECK_EQUAL(std::string(STR_HELLO_WORLD), std::string(result + 1));
}

BOOST_AUTO_TEST_CASE(test_int_constant_with_float)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_INT_CONSTANT_WITH_FLOAT, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_INT_CONSTANT_FLOAT, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_2, result[0]);
    BOOST_CHECK_EQUAL(EXPECTED_CONSTANT_SET, *(int*)(result + 1));
    BOOST_CHECK_CLOSE(FLOAT_3_14, *(float*)(result + 5), FLOAT_TOLERANCE);
}

BOOST_AUTO_TEST_CASE(test_word_type)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_WORD_TYPE, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_WORD_TYPE, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_3, result[0]);
    BOOST_CHECK_EQUAL(INT_65535, *(uint16_t*)(result + 1));
}

BOOST_AUTO_TEST_CASE(test_int_type)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_INT_TYPE, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_INT_TYPE, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_4, result[0]);
    BOOST_CHECK_EQUAL(INT_NEG_123456, *(int*)(result + 1));
}

BOOST_AUTO_TEST_CASE(test_float_type)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_FLOAT_TYPE, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_FLOAT_TYPE, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_5, result[0]);
    BOOST_CHECK_CLOSE(FLOAT_NEG_2_71828, *(float*)(result + 1), FLOAT_TOLERANCE);
}

BOOST_AUTO_TEST_CASE(test_length_string)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_LENGTH_STRING, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_LENGTH_STRING, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_6, result[0]);
    BOOST_CHECK_EQUAL(EXPECTED_STRING_LENGTH_TEST_STRING, result[1]);
    std::string actual(result + 2, EXPECTED_STRING_LENGTH_TEST_STRING);
    BOOST_CHECK_EQUAL(std::string(STR_TEST_STRING), actual);
}

BOOST_AUTO_TEST_CASE(test_multiple_types)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_MULTIPLE_TYPES, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_MULTIPLE_TYPES, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_7, result[0]);
    BOOST_CHECK_EQUAL(INT_42, *(int*)(result + 1));
    BOOST_CHECK_EQUAL(std::string(STR_MIXED_CASE), std::string(result + 5));
    int str_len = strlen(result + 5) + 1;
    BOOST_CHECK_CLOSE(FLOAT_1_5, *(float*)(result + 5 + str_len), FLOAT_TOLERANCE);
}

BOOST_AUTO_TEST_CASE(test_negative_values)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_NEGATIVE_VALUES, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_NEGATIVE_VALUES, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_8, result[0]);
    BOOST_CHECK_EQUAL(INT_NEG_100, *(int*)(result + 1));
    BOOST_CHECK_CLOSE(FLOAT_NEG_0_5, *(float*)(result + 5), FLOAT_TOLERANCE);
}

BOOST_AUTO_TEST_CASE(test_zero_value)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_ZERO_VALUE, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_ZERO_VALUE, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_9, result[0]);
    BOOST_CHECK_EQUAL(INT_0, *(int*)(result + 1));
}

BOOST_AUTO_TEST_CASE(test_multiple_constants_and_values)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_MULTIPLE_CONSTANTS_AND_VALUES, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_MULTIPLE_CONSTANTS_VALUES, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_10, result[0]);
    BOOST_CHECK_EQUAL(EXPECTED_CONSTANT_SET, *(int*)(result + 1));
    BOOST_CHECK_EQUAL(INT_100, *(int*)(result + 5));
    BOOST_CHECK_EQUAL(INT_200, *(int*)(result + 9));
}

BOOST_AUTO_TEST_CASE(test_parse_failing_in_close_encounter)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_PARSE_FAILING_IN_CLOSE_ENCOUNTER, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_PARSE_FAILING, res);
}

BOOST_AUTO_TEST_CASE(test_max_word_value)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_MAX_WORD_VALUE, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_MAX_WORD_VALUE, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_3, result[0]);
    BOOST_CHECK_EQUAL(INT_32767, *(uint16_t*)(result + 1));
}

BOOST_AUTO_TEST_CASE(test_float_no_fraction)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_FLOAT_NO_FRACTION, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_FLOAT_NO_FRACTION, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_5, result[0]);
    BOOST_CHECK_CLOSE(FLOAT_42_0, *(float*)(result + 1), FLOAT_TOLERANCE);
}

BOOST_AUTO_TEST_CASE(test_float_no_dot)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_FLOAT_NO_DOT, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_FLOAT_NO_DOT, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_5, result[0]);
    BOOST_CHECK_CLOSE(FLOAT_42_0, *(float*)(result + 1), FLOAT_TOLERANCE);
}

BOOST_AUTO_TEST_CASE(test_a_format_rest_of_input_string)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_A_FORMAT_REST_OF_INPUT_STRING, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_A_FORMAT_REST_STRING, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_11, result[0]);
    BOOST_CHECK_EQUAL(std::string(STR_THIS_IS_THE_ENTIRE_REST), std::string(result + 1));
}

BOOST_AUTO_TEST_CASE(test_a_format_with_spaces_and_special_chars)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_A_FORMAT_WITH_SPACES_AND_SPECIAL_CHARS, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_A_FORMAT_SPACES_SPECIAL, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_11, result[0]);
    BOOST_CHECK_EQUAL(std::string(STR_MULTIPLE_SPACES_AND_123_NUMBERS), std::string(result + 1));
}

BOOST_AUTO_TEST_CASE(test_a_format_only_command)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_A_FORMAT_ONLY_COMMAND, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_A_FORMAT_ONLY_COMMAND, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_11, result[0]);
    uint8_t terminator = result[1];
    BOOST_CHECK_EQUAL(INT_0, terminator);
}

BOOST_AUTO_TEST_CASE(test_A_format_rest_of_input_length_string)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_A_FORMAT_REST_OF_INPUT_LENGTH_STRING, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_A_FORMAT_LENGTH_STRING, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_12, result[0]);
    uint8_t length = result[1];
    std::string actual(result + 2, length);
    BOOST_CHECK_EQUAL(EXPECTED_LENGTH_PREFIXED_STRING, length);
    BOOST_CHECK_EQUAL(std::string(STR_LENGTH_PREFIXED_STRING_WITH_SPACES), actual);
}

BOOST_AUTO_TEST_CASE(test_A_format_empty_string)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_A_FORMAT_EMPTY_STRING, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_A_FORMAT_EMPTY_STRING, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_12, result[0]);
    uint8_t length = result[1];
    BOOST_CHECK_EQUAL(INT_0, length);
}

BOOST_AUTO_TEST_CASE(test_A_format_with_trailing_spaces)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_A_FORMAT_WITH_TRAILING_SPACES, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_A_FORMAT_TRAILING_SPACES, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_12, result[0]);
    uint8_t length = result[1];
    std::string actual(result + 2, length);
    BOOST_CHECK_EQUAL(EXPECTED_LENGTH_LEADING_TRAILING_SPACES, length);
    BOOST_CHECK_EQUAL(std::string(STR_LEADING_AND_TRAILING_SPACES), actual);
}

BOOST_AUTO_TEST_CASE(test_a_format_very_long_string)
{
    reset_result();
    std::string long_string(100, 'x');
    long_string.replace(10, 1, " ");
    long_string.replace(20, 1, " ");
    std::string input = CMD_11 " " + long_string;
    
    int res = parseInput((char **)formats, (char*)input.c_str(), (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_A_FORMAT_REST_STRING, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_11, result[0]);
    BOOST_CHECK_EQUAL(long_string, std::string(result + 1));
}

BOOST_AUTO_TEST_CASE(test_A_format_near_buffer_limit)
{
    reset_result();
    std::string long_string(200, 'a');
    std::string input = CMD_12 " " + long_string;
    
    int res = parseInput((char **)formats, (char*)input.c_str(), (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_A_FORMAT_LENGTH_STRING, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_12, result[0]);
    uint8_t length = result[1];
    BOOST_CHECK_EQUAL(200, length);
    std::string actual(result + 2, length);
    BOOST_CHECK_EQUAL(long_string, actual);
}

BOOST_AUTO_TEST_CASE(test_square_8)
{
    reset_result();
    std::string input = "square 8";
    
    int res = parseInput((char **)formats, (char*)input.c_str(), (char*)result);
    BOOST_CHECK_EQUAL(2, res);
    BOOST_CHECK_EQUAL(100, result[0]);
    int value = *((int*)(result+1));
    BOOST_CHECK_EQUAL(8, value);
}

BOOST_AUTO_TEST_CASE(test_long_basic_positive)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_LONG_BASIC, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_LONG_BASIC, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_13, result[0]);
    int64_t value = *(int64_t*)(result + 1);
    BOOST_CHECK_EQUAL(INT64_POS_LARGE, value);
}

BOOST_AUTO_TEST_CASE(test_long_basic_negative)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_LONG_NEGATIVE, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_LONG_NEGATIVE, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_13, result[0]);
    int64_t value = *(int64_t*)(result + 1);
    BOOST_CHECK_EQUAL(INT64_NEG_LARGE, value);
}

BOOST_AUTO_TEST_CASE(test_long_zero)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_LONG_ZERO, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_LONG_ZERO, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_13, result[0]);
    int64_t value = *(int64_t*)(result + 1);
    BOOST_CHECK_EQUAL(INT64_ZERO, value);
}

BOOST_AUTO_TEST_CASE(test_long_small_value)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_LONG_SMALL, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_LONG_SMALL, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_13, result[0]);
    int64_t value = *(int64_t*)(result + 1);
    BOOST_CHECK_EQUAL(INT64_SMALL, value);
}

BOOST_AUTO_TEST_CASE(test_long_constant_max)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_LONG_CONSTANT_MAX, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_LONG_CONSTANT, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_14, result[0]);
    int64_t constant_value = *(int64_t*)(result + 1);
    int64_t direct_value = *(int64_t*)(result + 1 + sizeof(int64_t));
    BOOST_CHECK_EQUAL(EXPECTED_CONSTANT_MAX, constant_value);
    BOOST_CHECK_EQUAL(INT64_SMALL, direct_value);
}

BOOST_AUTO_TEST_CASE(test_long_constant_min)
{
    reset_result();
    int res = parseInput((char **)formats, (char*)INPUT_TEST_LONG_CONSTANT_MIN, (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_LONG_CONSTANT, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_14, result[0]);
    int64_t constant_value = *(int64_t*)(result + 1);
    int64_t direct_value = *(int64_t*)(result + 1 + sizeof(int64_t));
    BOOST_CHECK_EQUAL(EXPECTED_CONSTANT_MIN, constant_value);
    BOOST_CHECK_EQUAL(INT64_NEG_SMALL, direct_value);
}

BOOST_AUTO_TEST_CASE(test_long_overflow_edge)
{
    // Test parsing near int64 limits
    reset_result();
    std::string input = CMD_13 " 9223372036854775806";  // One less than max
    int res = parseInput((char **)formats, (char*)input.c_str(), (char*)result);
    BOOST_CHECK_EQUAL(EXPECTED_RETURN_LONG_BASIC, res);
    BOOST_CHECK_EQUAL(EXPECTED_CMD_ID_13, result[0]);
    int64_t value = *(int64_t*)(result + 1);
    BOOST_CHECK_EQUAL(9223372036854775806LL, value);
}