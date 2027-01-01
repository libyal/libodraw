/*
 * Tools getopt functions test program
 *
 * Copyright (C) 2010-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "odraw_test_macros.h"
#include "odraw_test_unused.h"

#include "../odrawtools/odrawtools_getopt.h"

/* The test options used by the tests
 */
static const odrawtools_option_t odraw_test_tools_getopt_options[] =
{
	{ 'd', "digest_type", "The digest type" },
	{ 'h', NULL, "Print the usage information" },
	{ 0, "source", "The source image" },
	{ 'v', NULL, NULL }
};

/* Tests the odrawtools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int compare_result           = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = odrawtools_getopt_get_options_string(
	          odraw_test_tools_getopt_options,
	          4,
	          options_string,
	          16 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	ODRAW_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 3 );

	compare_result = system_string_compare(
	                  options_string,
	                  _SYSTEM_STRING( "d:h" ),
	                  3 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* Test without options
	 */
	result = odrawtools_getopt_get_options_string(
	          odraw_test_tools_getopt_options,
	          0,
	          options_string,
	          16 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = odrawtools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          16 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = odrawtools_getopt_get_options_string(
	          odraw_test_tools_getopt_options,
	          4,
	          NULL,
	          16 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = odrawtools_getopt_get_options_string(
	          odraw_test_tools_getopt_options,
	          4,
	          options_string,
	          0 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = odrawtools_getopt_get_options_string(
	          odraw_test_tools_getopt_options,
	          4,
	          options_string,
	          3 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the odrawtools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	size_t iterator     = 0;
	size_t read_count   = 0;
	int compare_result  = 0;
	int number_of_lines = 0;
	int result          = 0;

	/* Test error cases
	 */
	odrawtools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	odrawtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	odrawtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping text without indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "odraw_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	odrawtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "odraw_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	ODRAW_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	compare_result = narrow_string_compare(
	                  buffer,
	                  "The quick brown fox",
	                  19 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 3 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrapping text with indentation and long word
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "odraw_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	odrawtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* Tests the odrawtools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 */
	odrawtools_getopt_usage_fprint(
	 NULL,
	 "odrawtest",
	 "Test description",
	 odraw_test_tools_getopt_options,
	 4 );

	odrawtools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 odraw_test_tools_getopt_options,
	 4 );

	odrawtools_getopt_usage_fprint(
	 stdout,
	 "odrawtest",
	 "Test description",
	 NULL,
	 4 );

	/* Test regular cases
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "odraw_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	odrawtools_getopt_usage_fprint(
	 file_stream,
	 "odrawtest",
	 "Test description",
	 odraw_test_tools_getopt_options,
	 4 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "odraw_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	ODRAW_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage:",
	                 6 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc ODRAW_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] ODRAW_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc ODRAW_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] ODRAW_TEST_ATTRIBUTE_UNUSED )
#endif
{
	ODRAW_TEST_UNREFERENCED_PARAMETER( argc )
	ODRAW_TEST_UNREFERENCED_PARAMETER( argv )

	ODRAW_TEST_RUN(
	 "odrawtools_getopt_get_options_string",
	 odraw_test_tools_getopt_get_options_string );

	ODRAW_TEST_RUN(
	 "odrawtools_getopt_wrapped_fprint",
	 odraw_test_tools_getopt_wrapped_fprint );

	ODRAW_TEST_RUN(
	 "odrawtools_getopt_usage_fprint",
	 odraw_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
