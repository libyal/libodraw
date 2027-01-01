/*
 * Tools storage media buffer functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "odraw_test_libcerror.h"
#include "odraw_test_macros.h"
#include "odraw_test_memory.h"
#include "odraw_test_unused.h"

#include "../odrawtools/storage_media_buffer.h"

/* Tests the storage_media_buffer_initialize function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_storage_media_buffer_initialize(
     void )
{
	libcerror_error_t *error       = NULL;
	storage_media_buffer_t *buffer = NULL;
	int result                     = 0;

#if defined( HAVE_ODRAW_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases (size > 0 and size == 0)
	 */
	result = storage_media_buffer_initialize(
	          &buffer,
	          4096,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "buffer",
	 buffer );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = storage_media_buffer_free(
	          &buffer,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "buffer",
	 buffer );

	result = storage_media_buffer_initialize(
	          &buffer,
	          0,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = storage_media_buffer_free(
	          &buffer,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = storage_media_buffer_initialize(
	          NULL,
	          4096,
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

	buffer = (storage_media_buffer_t *) 0x12345678UL;

	result = storage_media_buffer_initialize(
	          &buffer,
	          4096,
	          &error );

	buffer = NULL;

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

		result = storage_media_buffer_initialize(
		          &buffer,
		          4096,
		          &error );

		if( odraw_test_malloc_attempts_before_fail != -1 )
		{
			odraw_test_malloc_attempts_before_fail = -1;

			if( buffer != NULL )
			{
				storage_media_buffer_free(
				 &buffer,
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
			 "buffer",
			 buffer );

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

		result = storage_media_buffer_initialize(
		          &buffer,
		          4096,
		          &error );

		if( odraw_test_memset_attempts_before_fail != -1 )
		{
			odraw_test_memset_attempts_before_fail = -1;

			if( buffer != NULL )
			{
				storage_media_buffer_free(
				 &buffer,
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
			 "buffer",
			 buffer );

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
	if( buffer != NULL )
	{
		storage_media_buffer_free(
		 &buffer,
		 NULL );
	}
	return( 0 );
}

/* Tests the storage_media_buffer_free function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_storage_media_buffer_free(
     void )
{
	libcerror_error_t *error       = NULL;
	storage_media_buffer_t *buffer = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = storage_media_buffer_free(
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

	/* Test free of NULL pointer
	 */
	result = storage_media_buffer_free(
	          &buffer,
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
	return( 0 );
}

/* Tests the storage_media_buffer_resize and storage_media_buffer_get_data functions
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_storage_media_buffer_resize_and_get_data(
     void )
{
	libcerror_error_t *error       = NULL;
	storage_media_buffer_t *buffer = NULL;
	uint8_t *data                  = NULL;
	size_t data_size               = 0;
	int result                     = 0;

	result = storage_media_buffer_initialize(
	          &buffer,
	          1024,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Resize to smaller size (no-op)
	 */
	result = storage_media_buffer_resize(
	          buffer,
	          512,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Resize to larger size
	 */
	result = storage_media_buffer_resize(
	          buffer,
	          8192,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test resize error cases
	 */
	result = storage_media_buffer_resize(
	          NULL,
	          8192,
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

	odraw_test_realloc_attempts_before_fail = 0;

	result = storage_media_buffer_resize(
	          buffer,
	          16384,
	          &error );

	if( odraw_test_realloc_attempts_before_fail != -1 )
	{
		odraw_test_realloc_attempts_before_fail = -1;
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
#endif /* defined( HAVE_ODRAW_TEST_MEMORY ) */

	/* Test get_data regular and error cases
	 */
	result = storage_media_buffer_get_data(
	          buffer,
	          &data,
	          &data_size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	ODRAW_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 0 );

	buffer->raw_buffer_data_size = 128;

	result = storage_media_buffer_get_data(
	          buffer,
	          &data,
	          &data_size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 128 );

	result = storage_media_buffer_get_data(
	          NULL,
	          &data,
	          &data_size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = storage_media_buffer_get_data(
	          buffer,
	          NULL,
	          &data_size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = storage_media_buffer_get_data(
	          buffer,
	          &data,
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = storage_media_buffer_free(
	          &buffer,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	 "storage_media_buffer_initialize",
	 odraw_test_tools_storage_media_buffer_initialize );

	ODRAW_TEST_RUN(
	 "storage_media_buffer_free",
	 odraw_test_tools_storage_media_buffer_free );

	ODRAW_TEST_RUN(
	 "storage_media_buffer_resize_and_get_data",
	 odraw_test_tools_storage_media_buffer_resize_and_get_data );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
