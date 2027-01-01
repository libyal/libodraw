/*
 * Tools process status functions test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( TIME_WITH_SYS_TIME )
#include <sys/time.h>
#include <time.h>
#elif defined( HAVE_SYS_TIME_H )
#include <sys/time.h>
#include <time.h>
#else
#include <time.h>
#endif

#include "odraw_test_libcerror.h"
#include "odraw_test_macros.h"
#include "odraw_test_memory.h"
#include "odraw_test_unused.h"

#include "../odrawtools/process_status.h"

/* Tests the process_status_get_ctime_string and process_status_get_time_elements_in_utc functions
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_process_status_time_functions(
     void )
{
	system_character_t time_string[ 32 ];
	struct tm time_elements;

	libcerror_error_t *error = NULL;
	time_t timestamp         = 100000;
	int result               = 0;

#if defined( HAVE_CTIME ) || defined( HAVE_CTIME_R ) || defined( WINAPI )

	result = process_status_get_ctime_string(
	          &timestamp,
	          time_string,
	          32,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = process_status_get_ctime_string(
	          NULL,
	          time_string,
	          32,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = process_status_get_ctime_string(
	          &timestamp,
	          NULL,
	          32,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = process_status_get_ctime_string(
	          &timestamp,
	          time_string,
	          10,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = process_status_get_ctime_string(
	          &timestamp,
	          time_string,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_CTIME ) || defined( HAVE_CTIME_R ) || defined( WINAPI ) */

#if defined( HAVE_GMTIME ) || defined( HAVE_GMTIME_R ) || defined( WINAPI )

	result = process_status_get_time_elements_in_utc(
	          &timestamp,
	          &time_elements,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = process_status_get_time_elements_in_utc(
	          NULL,
	          &time_elements,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = process_status_get_time_elements_in_utc(
	          &timestamp,
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_GMTIME ) || defined( HAVE_GMTIME_R ) || defined( WINAPI ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the process_status_initialize and process_status_free functions
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_process_status_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	process_status_t *process_status = NULL;
	int result                       = 0;

#if defined( HAVE_ODRAW_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 1;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	result = process_status_initialize(
	          &process_status,
	          _SYSTEM_STRING( "Verify" ),
	          _SYSTEM_STRING( "verified" ),
	          _SYSTEM_STRING( "Verified" ),
	          NULL,
	          0,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "process_status",
	 process_status );

	result = process_status_free(
	          &process_status,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = process_status_initialize(
	          NULL,
	          _SYSTEM_STRING( "Verify" ),
	          _SYSTEM_STRING( "verified" ),
	          _SYSTEM_STRING( "Verified" ),
	          NULL,
	          0,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	process_status = (process_status_t *) 0x12345678UL;

	result = process_status_initialize(
	          &process_status,
	          _SYSTEM_STRING( "Verify" ),
	          _SYSTEM_STRING( "verified" ),
	          _SYSTEM_STRING( "Verified" ),
	          NULL,
	          0,
	          &error );

	process_status = NULL;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = process_status_free(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_ODRAW_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		odraw_test_malloc_attempts_before_fail = test_number;

		result = process_status_initialize(
		          &process_status,
		          _SYSTEM_STRING( "Verify" ),
		          _SYSTEM_STRING( "verified" ),
		          _SYSTEM_STRING( "Verified" ),
		          NULL,
		          0,
		          &error );

		if( odraw_test_malloc_attempts_before_fail != -1 )
		{
			odraw_test_malloc_attempts_before_fail = -1;

			if( process_status != NULL )
			{
				process_status_free(
				 &process_status,
				 NULL );
			}
		}
		else
		{
			ODRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		odraw_test_memset_attempts_before_fail = test_number;

		result = process_status_initialize(
		          &process_status,
		          _SYSTEM_STRING( "Verify" ),
		          _SYSTEM_STRING( "verified" ),
		          _SYSTEM_STRING( "Verified" ),
		          NULL,
		          0,
		          &error );

		if( odraw_test_memset_attempts_before_fail != -1 )
		{
			odraw_test_memset_attempts_before_fail = -1;

			if( process_status != NULL )
			{
				process_status_free(
				 &process_status,
				 NULL );
			}
		}
		else
		{
			ODRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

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
	if( process_status != NULL )
	{
		process_status_free(
		 &process_status,
		 NULL );
	}
	return( 0 );
}

/* Tests the process_status lifecycle and fprint functions
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_process_status_lifecycle(
     void )
{
	FILE *output_stream              = NULL;
	libcerror_error_t *error         = NULL;
	process_status_t *process_status = NULL;
	int result                       = 0;

	output_stream = file_stream_open(
	                 _SYSTEM_STRING( "odraw_test_tools_process_status.log" ),
	                 FILE_STREAM_OPEN_WRITE );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	/* Test fprint functions directly
	 */
	process_status_timestamp_fprint(
	 NULL,
	 10 );

	process_status_timestamp_fprint(
	 output_stream,
	 45 );

	process_status_timestamp_fprint(
	 output_stream,
	 125 );

	process_status_timestamp_fprint(
	 output_stream,
	 3725 );

	process_status_timestamp_fprint(
	 output_stream,
	 90125 );

	process_status_bytes_per_second_fprint(
	 NULL,
	 2048,
	 1 );

	process_status_bytes_per_second_fprint(
	 output_stream,
	 512,
	 0 );

	process_status_bytes_per_second_fprint(
	 output_stream,
	 512,
	 1 );

	process_status_bytes_per_second_fprint(
	 output_stream,
	 4096,
	 1 );

	process_status_bytes_fprint(
	 NULL,
	 2048 );

	process_status_bytes_fprint(
	 output_stream,
	 512 );

	process_status_bytes_fprint(
	 output_stream,
	 4096 );

	/* Test start, update, update_unknown_total, stop
	 */
	result = process_status_initialize(
	          &process_status,
	          _SYSTEM_STRING( "Verify" ),
	          _SYSTEM_STRING( "verified" ),
	          _SYSTEM_STRING( "Verified" ),
	          output_stream,
	          1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_start(
	          process_status,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Force time difference so update prints progress with ETA
	 */
	process_status->start_timestamp -= 10;
	process_status->last_timestamp  -= 5;

	result = process_status_update(
	          process_status,
	          5000,
	          10000,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Update with 0 total bytes and >= total bytes
	 */
	result = process_status_update(
	          process_status,
	          0,
	          0,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	process_status->last_timestamp -= 2;

	result = process_status_update(
	          process_status,
	          10000,
	          10000,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Update unknown total
	 */
	process_status->last_timestamp -= 2;

	result = process_status_update_unknown_total(
	          process_status,
	          8192,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Stop with COMPLETED, ABORTED, FAILED, and invalid status
	 */
	result = process_status_stop(
	          process_status,
	          10000,
	          PROCESS_STATUS_COMPLETED,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_stop(
	          process_status,
	          5000,
	          PROCESS_STATUS_ABORTED,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_stop(
	          process_status,
	          5000,
	          PROCESS_STATUS_FAILED,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_stop(
	          process_status,
	          5000,
	          0,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* NULL error cases
	 */
	result = process_status_start(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = process_status_update(
	          NULL,
	          0,
	          100,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = process_status_update_unknown_total(
	          NULL,
	          100,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = process_status_stop(
	          NULL,
	          100,
	          PROCESS_STATUS_COMPLETED,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = process_status_free(
	          &process_status,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = file_stream_close(
	          output_stream );

	output_stream = NULL;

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
	if( process_status != NULL )
	{
		process_status_free(
		 &process_status,
		 NULL );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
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
	 "process_status_time_functions",
	 odraw_test_tools_process_status_time_functions );

	ODRAW_TEST_RUN(
	 "process_status_initialize",
	 odraw_test_tools_process_status_initialize );

	ODRAW_TEST_RUN(
	 "process_status_lifecycle",
	 odraw_test_tools_process_status_lifecycle );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
