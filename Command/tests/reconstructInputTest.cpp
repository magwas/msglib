#define BOOST_TEST_MODULE ReconstructInputTest
#include <boost/test/unit_test.hpp>
#include "cmdParser.h"
#include <cstring>
#include "cmdParserTestData.h"

namespace utf = boost::unit_test;

BOOST_AUTO_TEST_CASE(test_reconstruct_basic_string_with_command)
{
    reset_result();
    char* input = (char*)INPUT_TEST_BASIC_STRING_WITH_COMMAND;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(std::string(input), std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_int_constant_with_float)
{
    reset_result();
    char* input = (char*)INPUT_TEST_INT_CONSTANT_WITH_FLOAT;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(std::string(input), std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_word_type)
{
    reset_result();
    char* input = (char*)INPUT_TEST_WORD_TYPE;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(OUTPUT_TEST_WORD_TYPE, std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_int_type)
{
    reset_result();
    char* input = (char*)INPUT_TEST_INT_TYPE;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(std::string(input), std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_float_type)
{
    reset_result();
    char* input = (char*)INPUT_TEST_FLOAT_TYPE;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(std::string(input), std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_length_string)
{
    reset_result();
    char* input = (char*)INPUT_TEST_LENGTH_STRING;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(std::string(input), std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_multiple_types)
{
    reset_result();
    char* input = (char*)INPUT_TEST_MULTIPLE_TYPES;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(std::string(input), std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_negative_values)
{
    reset_result();
    char* input = (char*)INPUT_TEST_NEGATIVE_VALUES;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(std::string(input), std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_zero_value)
{
    reset_result();
    char* input = (char*)INPUT_TEST_ZERO_VALUE;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(std::string(input), std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_multiple_constants_and_values)
{
    reset_result();
    char* input = (char*)INPUT_TEST_MULTIPLE_CONSTANTS_AND_VALUES;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(std::string(input), std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_parse_failing_in_close_encounter)
{
    reset_result();
    char* input = (char*)INPUT_TEST_PARSE_FAILING_IN_CLOSE_ENCOUNTER;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(std::string(input), std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_max_word_value)
{
    reset_result();
    char* input = (char*)INPUT_TEST_MAX_WORD_VALUE;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(std::string(input), std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_float_no_fraction)
{
    reset_result();
    char* input = (char*)INPUT_TEST_FLOAT_NO_FRACTION;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(OUTPUT_TEST_FLOAT_NO_FRACTION, std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_float_no_dot)
{
    reset_result();
    char* input = (char*)INPUT_TEST_FLOAT_NO_DOT;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(std::string(input), std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_a_format_rest_of_input_string)
{
    reset_result();
    char* input = (char*)INPUT_TEST_A_FORMAT_REST_OF_INPUT_STRING;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(std::string(input), std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_a_format_with_spaces_and_special_chars)
{
    reset_result();
    char* input = (char*)INPUT_TEST_A_FORMAT_WITH_SPACES_AND_SPECIAL_CHARS;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(std::string(input), std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_a_format_only_command)
{
    reset_result();
    char* input = (char*)INPUT_TEST_A_FORMAT_ONLY_COMMAND;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(OUTPUT_TEST_A_FORMAT_ONLY_COMMAND, std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_a_format_rest_of_input_length_string)
{
    reset_result();
    char* input = (char*)INPUT_TEST_A_FORMAT_REST_OF_INPUT_LENGTH_STRING;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(std::string(input), std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_a_format_empty_string)
{
    reset_result();
    char* input = (char*)INPUT_TEST_A_FORMAT_EMPTY_STRING;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(OUTPUT_TEST_A_FORMAT_EMPTY_STRING, std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

BOOST_AUTO_TEST_CASE(test_reconstruct_a_format_with_trailing_spaces)
{
    reset_result();
    char* input = (char*)INPUT_TEST_A_FORMAT_WITH_TRAILING_SPACES;
    int parse_res = parseInput((char **)formats, input, (char*)result);
    char output_buffer[128];
    int reconstructed_length = reconstructInput((char **)formats, (char*)result, output_buffer);
    BOOST_CHECK_EQUAL(std::string(input), std::string(output_buffer));
    BOOST_CHECK_GT(reconstructed_length, 0);
    BOOST_CHECK_LT(reconstructed_length, 128);
}

