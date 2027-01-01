/*
 * Tools log handle test program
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

#include "odraw_test_function_hooks.h"
#include "odraw_test_libcerror.h"
#include "odraw_test_macros.h"
#include "odraw_test_memory.h"
#include "odraw_test_unused.h"

#include "../odrawtools/log_handle.h"

/* Tests the log_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_log_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	log_handle_t *log_handle        = NULL;
	int result                      = 0;

#if defined( HAVE_ODRAW_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = log_handle_initialize(
	          &log_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "log_handle",
	 log_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_free(
	          &log_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "log_handle",
	 log_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = log_handle_initialize(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	log_handle = (log_handle_t *) 0x12345678UL;

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	log_handle = NULL;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_ODRAW_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		odraw_test_malloc_attempts_before_fail = test_number;

		result = log_handle_initialize(
		          &log_handle,
		          &error );

		if( odraw_test_malloc_attempts_before_fail != -1 )
		{
			odraw_test_malloc_attempts_before_fail = -1;

			if( log_handle != NULL )
			{
				log_handle_free(
				 &log_handle,
				 NULL );
			}
		}
		else
		{
			ODRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ODRAW_TEST_ASSERT_IS_NULL(
			 "log_handle",
			 log_handle );

			ODRAW_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		odraw_test_memset_attempts_before_fail = test_number;

		result = log_handle_initialize(
		          &log_handle,
		          &error );

		if( odraw_test_memset_attempts_before_fail != -1 )
		{
			odraw_test_memset_attempts_before_fail = -1;

			if( log_handle != NULL )
			{
				log_handle_free(
				 &log_handle,
				 NULL );
			}
		}
		else
		{
			ODRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ODRAW_TEST_ASSERT_IS_NULL(
			 "log_handle",
			 log_handle );

			ODRAW_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_ODRAW_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the log_handle_free function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_log_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	log_handle_t *log_handle = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = log_handle_free(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test free without an initialized handle
	 */
	result = log_handle_free(
	          &log_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the log_handle_open, log_handle_close, and log_handle_printf functions
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_log_handle_open(
     void )
{
	uint8_t buffer[ 32 ];

	libcerror_error_t *error = NULL;
	log_handle_t *log_handle = NULL;
	FILE *file_stream        = NULL;
	size_t read_count        = 0;
	int result               = 0;

	/* Test error cases
	 */
	result = log_handle_open(
	          NULL,
	          _SYSTEM_STRING( "log_handle_test.log" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test printf with NULL handle
	 */
	log_handle_printf(
	 NULL,
	 "ignored\n" );

	/* Test opening without a filename
	 */
	result = log_handle_initialize(
	          &log_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_open(
	          log_handle,
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test printf with unopened stream
	 */
	log_handle_printf(
	 log_handle,
	 "ignored\n" );

	/* Test opening an invalid path
	 */
	result = log_handle_open(
	          log_handle,
	          _SYSTEM_STRING( "/nonexistent_odraw_dir_xyz/log_handle_test.log" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = log_handle_close(
	          log_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening and closing a log file
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "log_handle_test.log" ),
	               FILE_STREAM_OPEN_WRITE );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = log_handle_open(
	          log_handle,
	          _SYSTEM_STRING( "log_handle_test.log" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	log_handle_printf(
	 log_handle,
	 "log handle test\n" );

#if defined( ODRAW_TEST_FUNCTION_HOOKS )
	odraw_test_fclose_attempts_before_fail = 0;

	result = log_handle_close(
	          log_handle,
	          &error );

	if( odraw_test_fclose_attempts_before_fail != -1 )
	{
		odraw_test_fclose_attempts_before_fail = -1;
	}
	else
	{
		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		ODRAW_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( ODRAW_TEST_FUNCTION_HOOKS ) */

	result = log_handle_close(
	          log_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test closing without an open log stream
	 */
	result = log_handle_close(
	          log_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test closing an uninitialized handle
	 */
	result = log_handle_close(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test free when stream is still open
	 */
	result = log_handle_open(
	          log_handle,
	          _SYSTEM_STRING( "log_handle_test.log" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_free(
	          &log_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Verify the contents of the log file
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "log_handle_test.log" ),
	               FILE_STREAM_OPEN_READ );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	ODRAW_TEST_ASSERT_EQUAL_SIZE(
	 "read_count",
	 read_count,
	 (size_t) 16 );

	result = narrow_string_compare(
	          (char *) buffer,
	          "log handle test\n",
	          16 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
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
	 "log_handle_initialize",
	 odraw_test_tools_log_handle_initialize );

	ODRAW_TEST_RUN(
	 "log_handle_free",
	 odraw_test_tools_log_handle_free );

	ODRAW_TEST_RUN(
	 "log_handle_open",
	 odraw_test_tools_log_handle_open );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
