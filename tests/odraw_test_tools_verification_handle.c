/*
 * Tools verification_handle type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "odraw_test_getopt.h"
#include "odraw_test_libcerror.h"
#include "odraw_test_macros.h"
#include "odraw_test_memory.h"
#include "odraw_test_unused.h"

#include "../odrawtools/log_handle.h"
#include "../odrawtools/storage_media_buffer.h"
#include "../odrawtools/verification_handle.h"

/* Tests the verification_handle_initialize and verification_handle_free functions
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_verification_handle_initialize(
     void )
{
	libcerror_error_t *error                   = NULL;
	verification_handle_t *verification_handle = NULL;
	int result                                 = 0;

#if defined( HAVE_ODRAW_TEST_MEMORY )
	int number_of_malloc_fail_tests            = 10;
	int number_of_memset_fail_tests            = 1;
	int test_number                            = 0;
#endif

	/* Test regular cases with calculate_md5 == 1 and calculate_md5 == 0
	 */
	result = verification_handle_initialize(
	          &verification_handle,
	          1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "verification_handle",
	 verification_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = verification_handle_free(
	          &verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_initialize(
	          &verification_handle,
	          0,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_free(
	          &verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = verification_handle_initialize(
	          NULL,
	          1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	verification_handle = (verification_handle_t *) 0x12345678UL;

	result = verification_handle_initialize(
	          &verification_handle,
	          1,
	          &error );

	verification_handle = NULL;

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_free(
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

		result = verification_handle_initialize(
		          &verification_handle,
		          1,
		          &error );

		if( odraw_test_malloc_attempts_before_fail != -1 )
		{
			odraw_test_malloc_attempts_before_fail = -1;

			if( verification_handle != NULL )
			{
				verification_handle_free(
				 &verification_handle,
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

		result = verification_handle_initialize(
		          &verification_handle,
		          1,
		          &error );

		if( odraw_test_memset_attempts_before_fail != -1 )
		{
			odraw_test_memset_attempts_before_fail = -1;

			if( verification_handle != NULL )
			{
				verification_handle_free(
				 &verification_handle,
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
	if( verification_handle != NULL )
	{
		verification_handle_free(
		 &verification_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests verification_handle options, hashes, and verification workflow
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_verification_handle_workflow(
     const system_character_t *source )
{
	uint8_t sample_data[ 64 ];

	FILE *output_stream                        = NULL;
	libcerror_error_t *error                   = NULL;
	log_handle_t *log_handle                   = NULL;
	storage_media_buffer_t *buffer             = NULL;
	verification_handle_t *verification_handle = NULL;
	void *memset_result                        = NULL;
	ssize_t process_count                      = 0;
	int result                                 = 0;

	memset_result = memory_set(
	                 sample_data,
	                 0x42,
	                 64 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Test NULL handle error paths
	 */
	result = verification_handle_signal_abort(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "missing.cue" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_close(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	process_count = verification_handle_prepare_read_buffer(
	                 NULL,
	                 NULL,
	                 &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "process_count",
	 process_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	process_count = verification_handle_read_buffer(
	                 NULL,
	                 NULL,
	                 64,
	                 &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "process_count",
	 process_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_initialize_integrity_hash(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_update_integrity_hash(
	          NULL,
	          sample_data,
	          64,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_finalize_integrity_hash(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_verify_input(
	          NULL,
	          0,
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_set_process_buffer_size(
	          NULL,
	          _SYSTEM_STRING( "65536" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_set_additional_digest_types(
	          NULL,
	          _SYSTEM_STRING( "sha1" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_hash_values_fprint(
	          NULL,
	          stdout,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Initialize handle and test setters, digest hashes, and fprint
	 */
	result = verification_handle_initialize(
	          &verification_handle,
	          1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	output_stream = file_stream_open(
	                 _SYSTEM_STRING( "odraw_test_tools_verification_handle.log" ),
	                 FILE_STREAM_OPEN_WRITE );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	verification_handle->notify_stream = output_stream;

	result = verification_handle_set_process_buffer_size(
	          verification_handle,
	          _SYSTEM_STRING( "65536" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_set_process_buffer_size(
	          verification_handle,
	          _SYSTEM_STRING( "invalid_size" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Exercise every digest type alias
	 */
	result = verification_handle_set_additional_digest_types(
	          verification_handle,
	          _SYSTEM_STRING( "sha1,SHA1,sha-1,sha_1,SHA-1,SHA_1,sha256,SHA256,sha-256,sha_256,SHA-256,SHA_256,unknown" ),
	          &error );

	ODRAW_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Exercise prepare_read_buffer and read_buffer NULL buffer errors
	 */
	process_count = verification_handle_prepare_read_buffer(
	                 verification_handle,
	                 NULL,
	                 &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "process_count",
	 process_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	process_count = verification_handle_read_buffer(
	                 verification_handle,
	                 NULL,
	                 64,
	                 &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "process_count",
	 process_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	result = storage_media_buffer_initialize(
	          &buffer,
	          64,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	buffer->raw_buffer_data_size = 64;

	process_count = verification_handle_prepare_read_buffer(
	                 verification_handle,
	                 buffer,
	                 &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "process_count",
	 process_count,
	 (ssize_t) 64 );

	result = storage_media_buffer_free(
	          &buffer,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Exercise MD5 + SHA1 + SHA256 integrity hash lifecycle directly
	 */
	result = verification_handle_initialize_integrity_hash(
	          verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_update_integrity_hash(
	          verification_handle,
	          sample_data,
	          64,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_update_integrity_hash(
	          verification_handle,
	          NULL,
	          64,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_update_integrity_hash(
	          verification_handle,
	          sample_data,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_finalize_integrity_hash(
	          verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_hash_values_fprint(
	          verification_handle,
	          output_stream,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = verification_handle_hash_values_fprint(
	          verification_handle,
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test update/finalize error cases when contexts are not initialized
	 */
	result = verification_handle_update_integrity_hash(
	          verification_handle,
	          sample_data,
	          16,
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

	result = verification_handle_finalize_integrity_hash(
	          verification_handle,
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

#if defined( HAVE_ODRAW_TEST_MEMORY )
	/* Test malloc failures in initialize_integrity_hash (MD5, SHA1, SHA256)
	 */
	odraw_test_malloc_attempts_before_fail = 0;

	result = verification_handle_initialize_integrity_hash(
	          verification_handle,
	          &error );

	if( odraw_test_malloc_attempts_before_fail != -1 )
	{
		odraw_test_malloc_attempts_before_fail = -1;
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
	odraw_test_malloc_attempts_before_fail = 1;

	result = verification_handle_initialize_integrity_hash(
	          verification_handle,
	          &error );

	if( odraw_test_malloc_attempts_before_fail != -1 )
	{
		odraw_test_malloc_attempts_before_fail = -1;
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
	odraw_test_malloc_attempts_before_fail = 2;

	result = verification_handle_initialize_integrity_hash(
	          verification_handle,
	          &error );

	if( odraw_test_malloc_attempts_before_fail != -1 )
	{
		odraw_test_malloc_attempts_before_fail = -1;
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
	/* Test malloc failures in set_additional_digest_types
	 */
	odraw_test_malloc_attempts_before_fail = 0;

	result = verification_handle_set_additional_digest_types(
	          verification_handle,
	          _SYSTEM_STRING( "sha1,sha256" ),
	          &error );

	if( odraw_test_malloc_attempts_before_fail != -1 )
	{
		odraw_test_malloc_attempts_before_fail = -1;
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
#endif /* defined( HAVE_ODRAW_TEST_MEMORY ) */

	/* Test open_input with missing file and close when not open
	 */
	result = verification_handle_open_input(
	          verification_handle,
	          _SYSTEM_STRING( "nonexistent_odraw_verify_test.cue" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = verification_handle_close(
	          verification_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test full verify_input with real specimen, log_handle, status printing, and abort
	 */
	if( source != NULL )
	{
		result = log_handle_initialize(
		          &log_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = log_handle_open(
		          log_handle,
		          _SYSTEM_STRING( "odraw_test_tools_verification_hash.log" ),
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = verification_handle_open_input(
		          verification_handle,
		          source,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = verification_handle_verify_input(
		          verification_handle,
		          1,
		          log_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = verification_handle_close(
		          verification_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		/* Test abort path during verify_input
		 */
		result = verification_handle_open_input(
		          verification_handle,
		          source,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = verification_handle_signal_abort(
		          verification_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		verification_handle->process_buffer_size = 2048;

		result = verification_handle_verify_input(
		          verification_handle,
		          1,
		          NULL,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = verification_handle_close(
		          verification_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = log_handle_close(
		          log_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = log_handle_free(
		          &log_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = verification_handle_free(
	          &verification_handle,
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
	if( buffer != NULL )
	{
		storage_media_buffer_free(
		 &buffer,
		 NULL );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( verification_handle != NULL )
	{
		verification_handle_free(
		 &verification_handle,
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
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	system_character_t *source = NULL;
	system_integer_t option    = 0;

	while( ( option = odraw_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	ODRAW_TEST_RUN(
	 "verification_handle_initialize",
	 odraw_test_tools_verification_handle_initialize );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	ODRAW_TEST_RUN_WITH_ARGS(
	 "verification_handle_workflow",
	 odraw_test_tools_verification_handle_workflow,
	 source );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
