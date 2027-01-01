/*
 * Library handle type test program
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

#include "odraw_test_functions.h"
#include "odraw_test_getopt.h"
#include "odraw_test_libbfio.h"
#include "odraw_test_libcerror.h"
#include "odraw_test_libclocale.h"
#include "odraw_test_libodraw.h"
#include "odraw_test_macros.h"
#include "odraw_test_memory.h"

#include "../libodraw/libodraw_handle.h"
#include "../libodraw/libodraw_sector_range.h"
#include "../libodraw/libodraw_track_value.h"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make odraw_test_handle generate verbose output
#define ODRAW_TEST_HANDLE_VERBOSE
 */

/* Creates and opens a source handle
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_open_source(
     libodraw_handle_t **handle,
     const system_character_t *source,
     libcerror_error_t **error )
{
	static char *function = "odraw_test_handle_open_source";
	int result            = 0;

	if( handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid handle.",
		 function );

		return( -1 );
	}
	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( libodraw_handle_initialize(
	     handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize handle.",
		 function );

		goto on_error;
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libodraw_handle_open_wide(
	          *handle,
	          source,
	          LIBODRAW_OPEN_READ,
	          error );
#else
	result = libodraw_handle_open(
	          *handle,
	          source,
	          LIBODRAW_OPEN_READ,
	          error );
#endif
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open handle.",
		 function );

		goto on_error;
	}
	if( libodraw_handle_open_data_files(
	     *handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open data files.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *handle != NULL )
	{
		libodraw_handle_free(
		 handle,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source handle
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_close_source(
     libodraw_handle_t **handle,
     libcerror_error_t **error )
{
	static char *function = "odraw_test_handle_close_source";
	int result            = 0;

	if( handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid handle.",
		 function );

		return( -1 );
	}
	if( libodraw_handle_close(
	     *handle,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close handle.",
		 function );

		result = -1;
	}
	if( libodraw_handle_free(
	     handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free handle.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libodraw_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libodraw_handle_t *handle       = NULL;
	int result                      = 0;

#if defined( HAVE_ODRAW_TEST_MEMORY )
	int number_of_malloc_fail_tests = 16;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_free(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_initialize(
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

	handle = (libodraw_handle_t *) 0x12345678UL;

	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	handle = NULL;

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
		/* Test libodraw_handle_initialize with malloc failing
		 */
		odraw_test_malloc_attempts_before_fail = test_number;

		result = libodraw_handle_initialize(
		          &handle,
		          &error );

		if( odraw_test_malloc_attempts_before_fail != -1 )
		{
			odraw_test_malloc_attempts_before_fail = -1;

			if( handle != NULL )
			{
				libodraw_handle_free(
				 &handle,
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
			 "handle",
			 handle );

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
		/* Test libodraw_handle_initialize with memset failing
		 */
		odraw_test_memset_attempts_before_fail = test_number;

		result = libodraw_handle_initialize(
		          &handle,
		          &error );

		if( odraw_test_memset_attempts_before_fail != -1 )
		{
			odraw_test_memset_attempts_before_fail = -1;

			if( handle != NULL )
			{
				libodraw_handle_free(
				 &handle,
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
			 "handle",
			 handle );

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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_free function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libodraw_handle_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_handle_open function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error  = NULL;
	libodraw_handle_t *handle = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = odraw_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libodraw_handle_open(
	          handle,
	          narrow_source,
	          LIBODRAW_OPEN_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_open(
	          handle,
	          narrow_source,
	          LIBODRAW_OPEN_READ,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libodraw_handle_open_wide function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error  = NULL;
	libodraw_handle_t *handle = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = odraw_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libodraw_handle_open_wide(
	          handle,
	          wide_source,
	          LIBODRAW_OPEN_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_open_wide(
	          handle,
	          wide_source,
	          LIBODRAW_OPEN_READ,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libodraw_handle_open_data_files function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_open_data_files(
      const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error        = NULL;
	libodraw_handle_t *handle       = NULL;
	libodraw_handle_t *fresh_handle = NULL;
	int number_of_data_files        = 0;
	int result                      = 0;

	/* Initialize test
	 */
	result = odraw_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_open(
	          handle,
	          narrow_source,
	          LIBODRAW_OPEN_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_open_data_files(
	          handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_get_number_of_data_files(
	          handle,
	          &number_of_data_files,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_data_files",
	 number_of_data_files,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_open_data_files(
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

	/* Opening the data files a second time fails because
	 * the data file IO pool entries are already set
	 */
	result = libodraw_handle_open_data_files(
	          handle,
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

	result = libodraw_handle_initialize(
	          &fresh_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "fresh_handle",
	 fresh_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_open_data_files(
	          fresh_handle,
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

	result = libodraw_handle_free(
	          &fresh_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "fresh_handle",
	 fresh_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = odraw_test_handle_close_source(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( fresh_handle != NULL )
	{
		libodraw_handle_free(
		 &fresh_handle,
		 NULL );
	}
	if( handle != NULL )
	{
		odraw_test_handle_close_source(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )

/* Tests the libodraw_handle_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_open_file_io_handle(
      const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error         = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libodraw_handle_t *handle        = NULL;
	int number_of_tracks             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = odraw_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_open_file_io_handle(
	          NULL,
	          NULL,
	          LIBODRAW_OPEN_READ,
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

	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_file_set_name(
	          file_io_handle,
	          narrow_source,
	          narrow_string_length( narrow_source ) + 1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_open_file_io_handle(
	          handle,
	          NULL,
	          LIBODRAW_OPEN_READ,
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

	result = libodraw_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          0,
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

	result = libodraw_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBODRAW_OPEN_WRITE,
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

	/* Test regular cases
	 */
	result = libodraw_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBODRAW_OPEN_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Verify that the TOC file was read and parsed
	 */
	result = libodraw_handle_get_number_of_tracks(
	          handle,
	          &number_of_tracks,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_tracks",
	 number_of_tracks,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Opening the handle a second time fails because the
	 * TOC file IO handle is already set
	 */
	result = libodraw_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBODRAW_OPEN_READ,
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

	/* Clean up
	 */
	result = libodraw_handle_close(
	          handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_free(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_open_handle_io_handle function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_open_handle_io_handle(
      const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error         = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libodraw_handle_t *handle        = NULL;
	int number_of_tracks             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = odraw_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_open_handle_io_handle(
	          NULL,
	          NULL,
	          LIBODRAW_OPEN_READ,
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

	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_file_set_name(
	          file_io_handle,
	          narrow_source,
	          narrow_string_length( narrow_source ) + 1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_open_handle_io_handle(
	          handle,
	          NULL,
	          LIBODRAW_OPEN_READ,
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

	result = libodraw_handle_open_handle_io_handle(
	          handle,
	          file_io_handle,
	          0,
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

	result = libodraw_handle_open_handle_io_handle(
	          handle,
	          file_io_handle,
	          LIBODRAW_OPEN_WRITE,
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

	/* Test regular cases
	 */
	result = libodraw_handle_open_handle_io_handle(
	          handle,
	          file_io_handle,
	          LIBODRAW_OPEN_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Verify that the TOC file was read and parsed
	 */
	result = libodraw_handle_get_number_of_tracks(
	          handle,
	          &number_of_tracks,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_tracks",
	 number_of_tracks,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Opening the handle a second time fails because the
	 * TOC file IO handle is already set
	 */
	result = libodraw_handle_open_handle_io_handle(
	          handle,
	          file_io_handle,
	          LIBODRAW_OPEN_READ,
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

	/* Clean up
	 */
	result = libodraw_handle_close(
	          handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_free(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_open_data_files_file_io_pool function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_open_data_files_file_io_pool(
      const system_character_t *source )
{
	char basename[ 256 ];
	char data_file_name[ 256 ];
	char data_file_path[ 512 ];
	char narrow_source[ 256 ];

	libcerror_error_t *error         = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libbfio_pool_t *file_io_pool     = NULL;
	libodraw_data_file_t *data_file  = NULL;
	libodraw_handle_t *handle        = NULL;
	libodraw_handle_t *fresh_handle  = NULL;
	const char *data_file_name_start = NULL;
	char *copy_result                = NULL;
	size_t basename_length           = 0;
	size_t data_file_name_length     = 0;
	size_t data_file_path_length     = 0;
	int basename_is_set              = 0;
	int data_file_index              = 0;
	int number_of_data_files         = 0;
	int number_of_tracks             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = odraw_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_open(
	          handle,
	          narrow_source,
	          LIBODRAW_OPEN_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_open_data_files_file_io_pool(
	          NULL,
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

	result = libodraw_handle_initialize(
	          &fresh_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "fresh_handle",
	 fresh_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_open_data_files_file_io_pool(
	          fresh_handle,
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

	result = libodraw_handle_free(
	          &fresh_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "fresh_handle",
	 fresh_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_open_data_files_file_io_pool(
	          handle,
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

	/* Test regular cases
	 */
	result = libodraw_handle_get_number_of_data_files(
	          handle,
	          &number_of_data_files,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_data_files",
	 number_of_data_files,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_internal_handle_get_basename(
	          (libodraw_internal_handle_t *) handle,
	          basename,
	          256,
	          &error );

	ODRAW_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	basename_is_set = result;

	if( basename_is_set != 0 )
	{
		basename_length = narrow_string_length(
		                   basename );
	}
	result = libbfio_pool_initialize(
	          &file_io_pool,
	          number_of_data_files,
	          number_of_data_files,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_pool",
	 file_io_pool );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( data_file_index = 0;
	     data_file_index < number_of_data_files;
	     data_file_index++ )
	{
		result = libodraw_handle_get_data_file(
		          handle,
		          data_file_index,
		          &data_file,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ODRAW_TEST_ASSERT_IS_NOT_NULL(
		 "data_file",
		 data_file );

		ODRAW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libodraw_data_file_get_filename(
		          data_file,
		          data_file_name,
		          256,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ODRAW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libodraw_data_file_free(
		          &data_file,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ODRAW_TEST_ASSERT_IS_NULL(
		 "data_file",
		 data_file );

		ODRAW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		data_file_name_length = narrow_string_length(
		                         data_file_name );

#if defined( WINAPI )
		data_file_name_start = narrow_string_search_character_reverse(
		                        data_file_name,
		                        (int) '\\',
		                        data_file_name_length + 1 );
#else
		data_file_name_start = narrow_string_search_character_reverse(
		                        data_file_name,
		                        (int) '/',
		                        data_file_name_length + 1 );
#endif
		if( data_file_name_start != NULL )
		{
			data_file_name_start++;

			data_file_name_length = narrow_string_length(
			                         data_file_name_start );
		}
		else
		{
			data_file_name_start = data_file_name;
		}
		if( basename_is_set != 0 )
		{
			copy_result = narrow_string_copy(
			               data_file_path,
			               basename,
			               basename_length );

			ODRAW_TEST_ASSERT_IS_NOT_NULL(
			 "copy_result",
			 copy_result );

			copy_result = narrow_string_copy(
			               &( data_file_path[ basename_length ] ),
			               data_file_name_start,
			               data_file_name_length + 1 );

			ODRAW_TEST_ASSERT_IS_NOT_NULL(
			 "copy_result",
			 copy_result );

			data_file_path_length = basename_length + data_file_name_length;
		}
		else
		{
			copy_result = narrow_string_copy(
			               data_file_path,
			               data_file_name_start,
			               data_file_name_length + 1 );

			ODRAW_TEST_ASSERT_IS_NOT_NULL(
			 "copy_result",
			 copy_result );

			data_file_path_length = data_file_name_length;
		}
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ODRAW_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		ODRAW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_file_set_name(
		          file_io_handle,
		          data_file_path,
		          data_file_path_length + 1,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ODRAW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_open(
		          file_io_handle,
		          LIBBFIO_ACCESS_FLAG_READ,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ODRAW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_pool_set_handle(
		          file_io_pool,
		          data_file_index,
		          file_io_handle,
		          LIBBFIO_ACCESS_FLAG_READ,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ODRAW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		file_io_handle = NULL;
	}
	result = libodraw_handle_open_data_files_file_io_pool(
	          handle,
	          file_io_pool,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Verify that the TOC file was read and parsed
	 */
	result = libodraw_handle_get_number_of_tracks(
	          handle,
	          &number_of_tracks,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_tracks",
	 number_of_tracks,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Opening the data files a second time fails because the
	 * data file IO pool is already set
	 */
	result = libodraw_handle_open_data_files_file_io_pool(
	          handle,
	          file_io_pool,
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

	/* Clean up
	 */
	result = odraw_test_handle_close_source(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_close_all(
	          file_io_pool,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "file_io_pool",
	 file_io_pool );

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
	if( data_file != NULL )
	{
		libodraw_data_file_free(
		 &data_file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( handle != NULL )
	{
		odraw_test_handle_close_source(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT ) */

/* Tests the libodraw_handle_close function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libodraw_handle_close(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_handle_open and libodraw_handle_close functions
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error  = NULL;
	libodraw_handle_t *handle = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libodraw_handle_open_wide(
	          handle,
	          source,
	          LIBODRAW_OPEN_READ,
	          &error );
#else
	result = libodraw_handle_open(
	          handle,
	          source,
	          LIBODRAW_OPEN_READ,
	          &error );
#endif

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_close(
	          handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libodraw_handle_open_wide(
	          handle,
	          source,
	          LIBODRAW_OPEN_READ,
	          &error );
#else
	result = libodraw_handle_open(
	          handle,
	          source,
	          LIBODRAW_OPEN_READ,
	          &error );
#endif

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_close(
	          handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_signal_abort(
     libodraw_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libodraw_handle_signal_abort(
	          handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_signal_abort(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_handle_read_buffer function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_read_buffer(
     libodraw_handle_t *handle )
{
	uint8_t buffer[ 128 ];

	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	ssize_t read_count       = 0;

	/* Test regular cases
	 */
	read_count = libodraw_handle_read_buffer(
	              handle,
	              buffer,
	              16,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libodraw_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libodraw_handle_read_buffer(
	              NULL,
	              buffer,
	              16,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libodraw_handle_read_buffer(
	              handle,
	              NULL,
	              16,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libodraw_handle_read_buffer(
	              handle,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_handle_read_buffer_at_offset function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_read_buffer_at_offset(
      libodraw_handle_t *handle )
{
	uint8_t buffer[ 128 ];

	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	size64_t size            = 0;
	ssize_t read_count       = 0;

	/* Test regular cases
	 */
	read_count = libodraw_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              16,
	              0,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libodraw_handle_seek_offset(
	          handle,
	          0,
	          SEEK_END,
	          &error );

	ODRAW_TEST_ASSERT_NOT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	size = (size64_t) offset;

	read_count = libodraw_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              16,
	              (off64_t) ( size - 16 ),
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reading at the end of the media returns 0
	 */
	read_count = libodraw_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              16,
	              (off64_t) size,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libodraw_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libodraw_handle_read_buffer_at_offset(
	              NULL,
	              buffer,
	              16,
	              0,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libodraw_handle_read_buffer_at_offset(
	              handle,
	              NULL,
	              16,
	              0,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libodraw_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              0,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libodraw_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              16,
	              -1,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_handle_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_seek_offset(
     libodraw_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	size64_t size            = 0;

	/* Test regular cases
	 */
	offset = libodraw_handle_seek_offset(
	          handle,
	          1024,
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 1024 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libodraw_handle_seek_offset(
	          handle,
	          -512,
	          SEEK_CUR,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 512 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libodraw_handle_seek_offset(
	          handle,
	          0,
	          SEEK_END,
	          &error );

	ODRAW_TEST_ASSERT_NOT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	size = (size64_t) offset;

	offset = libodraw_handle_seek_offset(
	          handle,
	          (off64_t) ( size + 512 ),
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) ( size + 512 ) );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libodraw_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libodraw_handle_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libodraw_handle_seek_offset(
	          handle,
	          -1,
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libodraw_handle_seek_offset(
	          handle,
	          -1,
	          SEEK_CUR,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	offset = libodraw_handle_seek_offset(
	          handle,
	          (off64_t) ( -1 * ( size + 1 ) ),
	          SEEK_END,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_handle_get_offset function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_get_offset(
     libodraw_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	int offset_is_set        = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libodraw_handle_get_offset(
	          handle,
	          &offset,
	          &error );

	ODRAW_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset_is_set = result;

	/* Test error cases
	 */
	result = libodraw_handle_get_offset(
	          NULL,
	          &offset,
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

	if( offset_is_set != 0 )
	{
		result = libodraw_handle_get_offset(
		          handle,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )

/* Tests the libodraw_internal_handle_get_basename_size function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_internal_handle_get_basename_size(
     libodraw_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	size_t basename_size     = 0;
	int basename_size_is_set = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libodraw_internal_handle_get_basename_size(
	          (libodraw_internal_handle_t *) handle,
	          &basename_size,
	          &error );

	ODRAW_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	basename_size_is_set = result;

	/* Test error cases
	 */
	result = libodraw_internal_handle_get_basename_size(
	          NULL,
	          &basename_size,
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

	if( basename_size_is_set != 0 )
	{
		result = libodraw_internal_handle_get_basename_size(
		          (libodraw_internal_handle_t *) handle,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libodraw_internal_handle_get_basename_size_wide function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_internal_handle_get_basename_size_wide(
     libodraw_handle_t *handle )
{
	libcerror_error_t *error      = NULL;
	size_t basename_size_wide     = 0;
	int basename_size_wide_is_set = 0;
	int result                    = 0;

	/* Test regular cases
	 */
	result = libodraw_internal_handle_get_basename_size_wide(
	          (libodraw_internal_handle_t *) handle,
	          &basename_size_wide,
	          &error );

	ODRAW_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	basename_size_wide_is_set = result;

	/* Test error cases
	 */
	result = libodraw_internal_handle_get_basename_size_wide(
	          NULL,
	          &basename_size_wide,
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

	if( basename_size_wide_is_set != 0 )
	{
		result = libodraw_internal_handle_get_basename_size_wide(
		          (libodraw_internal_handle_t *) handle,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

#endif /* defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )

/* Tests the libodraw_handle_open_read function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_open_read(
      libodraw_handle_t *handle )
{
	libcerror_error_t *error                    = NULL;
	libodraw_internal_handle_t *internal_handle = NULL;
	int number_of_tracks                        = 0;
	int result                                  = 0;

	/* Test regular cases
	 */
	internal_handle = (libodraw_internal_handle_t *) handle;

	result = libodraw_handle_open_read(
	          internal_handle,
	          internal_handle->toc_file_io_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Verify that the TOC file was read and parsed
	 */
	result = libodraw_handle_get_number_of_tracks(
	          handle,
	          &number_of_tracks,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_tracks",
	 number_of_tracks,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Restore track and session sector counts cleared by re-reading the TOC
	 */
	result = libodraw_handle_set_media_values(
	          internal_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_open_read(
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_handle_open_data_file function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_open_data_file(
      const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error                    = NULL;
	libodraw_handle_t *handle                   = NULL;
	libodraw_handle_t *fresh_handle             = NULL;
	libodraw_internal_handle_t *internal_handle = NULL;
	int number_of_data_files                    = 0;
	int result                                  = 0;

	/* Initialize test
	 */
	result = odraw_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_open(
	          handle,
	          narrow_source,
	          LIBODRAW_OPEN_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_handle = (libodraw_internal_handle_t *) handle;

	/* Test regular cases
	 */
	result = libodraw_handle_open_data_file(
	          internal_handle,
	          0,
	          narrow_source,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_open_data_file(
	          NULL,
	          0,
	          narrow_source,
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

	result = libodraw_handle_get_number_of_data_files(
	          handle,
	          &number_of_data_files,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_open_data_file(
	          internal_handle,
	          number_of_data_files,
	          narrow_source,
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

	result = libodraw_handle_open_data_file(
	          internal_handle,
	          0,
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

	result = libodraw_handle_initialize(
	          &fresh_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "fresh_handle",
	 fresh_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_open_data_file(
	          (libodraw_internal_handle_t *) fresh_handle,
	          0,
	          narrow_source,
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

	result = libodraw_handle_free(
	          &fresh_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "fresh_handle",
	 fresh_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = odraw_test_handle_close_source(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( fresh_handle != NULL )
	{
		libodraw_handle_free(
		 &fresh_handle,
		 NULL );
	}
	if( handle != NULL )
	{
		odraw_test_handle_close_source(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libodraw_handle_open_data_file_wide function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_open_data_file_wide(
      const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error                    = NULL;
	libodraw_handle_t *handle                   = NULL;
	libodraw_handle_t *fresh_handle             = NULL;
	libodraw_internal_handle_t *internal_handle = NULL;
	int number_of_data_files                    = 0;
	int result                                  = 0;

	/* Initialize test
	 */
	result = odraw_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_open_wide(
	          handle,
	          wide_source,
	          LIBODRAW_OPEN_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_handle = (libodraw_internal_handle_t *) handle;

	/* Test regular cases
	 */
	result = libodraw_handle_open_data_file_wide(
	          internal_handle,
	          0,
	          wide_source,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_open_data_file_wide(
	          NULL,
	          0,
	          wide_source,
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

	result = libodraw_handle_get_number_of_data_files(
	          handle,
	          &number_of_data_files,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_open_data_file_wide(
	          internal_handle,
	          number_of_data_files,
	          wide_source,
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

	result = libodraw_handle_open_data_file_wide(
	          internal_handle,
	          0,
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

	result = libodraw_handle_initialize(
	          &fresh_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "fresh_handle",
	 fresh_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_open_data_file_wide(
	          (libodraw_internal_handle_t *) fresh_handle,
	          0,
	          wide_source,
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

	result = libodraw_handle_free(
	          &fresh_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "fresh_handle",
	 fresh_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = odraw_test_handle_close_source(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( fresh_handle != NULL )
	{
		libodraw_handle_free(
		 &fresh_handle,
		 NULL );
	}
	if( handle != NULL )
	{
		odraw_test_handle_close_source(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libodraw_handle_open_data_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_open_data_file_io_handle(
      const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error                    = NULL;
	libbfio_handle_t *file_io_handle            = NULL;
	libodraw_handle_t *handle                   = NULL;
	libodraw_handle_t *fresh_handle             = NULL;
	libodraw_internal_handle_t *internal_handle = NULL;
	int result                                  = 0;

	/* Initialize test
	 */
	result = odraw_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_open(
	          handle,
	          narrow_source,
	          LIBODRAW_OPEN_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_handle = (libodraw_internal_handle_t *) handle;

	/* Test regular cases
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_file_set_name(
	          file_io_handle,
	          narrow_source,
	          narrow_string_length( narrow_source ) + 1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_open_data_file_io_handle(
	          internal_handle,
	          0,
	          file_io_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_open_data_file_io_handle(
	          NULL,
	          0,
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

	result = libodraw_handle_open_data_file_io_handle(
	          internal_handle,
	          0,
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

	result = libodraw_handle_initialize(
	          &fresh_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "fresh_handle",
	 fresh_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_open_data_file_io_handle(
	          (libodraw_internal_handle_t *) fresh_handle,
	          0,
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

	result = libodraw_handle_free(
	          &fresh_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "fresh_handle",
	 fresh_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = odraw_test_handle_close_source(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( fresh_handle != NULL )
	{
		libodraw_handle_free(
		 &fresh_handle,
		 NULL );
	}
	if( handle != NULL )
	{
		odraw_test_handle_close_source(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_read_buffer_from_track function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_read_buffer_from_track(
      libodraw_handle_t *handle )
{
	uint8_t buffer[ 128 ];

	libcerror_error_t *error                    = NULL;
	libodraw_internal_handle_t *internal_handle = NULL;
	off64_t offset                              = 0;
	off64_t read_offset                         = 0;
	size64_t size                               = 0;
	uint64_t data_file_start_sector             = 0;
	uint64_t track_number_of_sectors            = 0;
	uint64_t track_start_sector                 = 0;
	uint32_t bytes_per_sector                   = 0;
	ssize_t read_count                          = 0;
	uint8_t track_type                          = 0;
	int data_file_index                         = 0;
	int result                                  = 0;

	/* Test regular cases
	 */
	internal_handle = (libodraw_internal_handle_t *) handle;

	read_count = libodraw_handle_read_buffer_from_track(
	              internal_handle,
	              buffer,
	              16,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read from a sector within the track at a non-zero offset
	 */
	result = libodraw_handle_get_bytes_per_sector(
	          handle,
	          &bytes_per_sector,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_get_track(
	          handle,
	          0,
	          &track_start_sector,
	          &track_number_of_sectors,
	          &track_type,
	          &data_file_index,
	          &data_file_start_sector,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( track_number_of_sectors > 100 )
	{
		read_offset = (off64_t) ( ( track_start_sector + 100 ) * bytes_per_sector );
	}
	else if( track_number_of_sectors > 1 )
	{
		read_offset = (off64_t) ( ( track_start_sector + 1 ) * bytes_per_sector );
	}
	else
	{
		read_offset = (off64_t) ( track_start_sector * bytes_per_sector ) + 16;
	}
	offset = libodraw_handle_seek_offset(
	          handle,
	          read_offset,
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 read_offset );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libodraw_handle_read_buffer_from_track(
	              internal_handle,
	              buffer,
	              16,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libodraw_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libodraw_handle_read_buffer_from_track(
	              NULL,
	              buffer,
	              16,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Reading beyond the last track fails
	 */
	size = 0;

	result = libodraw_handle_get_media_size(
	          handle,
	          &size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libodraw_handle_seek_offset(
	          handle,
	          (off64_t) size,
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) size );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libodraw_handle_read_buffer_from_track(
	              internal_handle,
	              buffer,
	              16,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Reset offset to 0
	 */
	offset = libodraw_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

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

/* Tests the libodraw_handle_read_buffer_from_run_out function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_read_buffer_from_run_out(
      libodraw_handle_t *handle )
{
	uint8_t buffer[ 128 ];

	libcerror_error_t *error                    = NULL;
	libodraw_internal_handle_t *internal_handle = NULL;
	ssize_t read_count                          = 0;

	/* The test handle does not contain run-outs
	 */
	internal_handle = (libodraw_internal_handle_t *) handle;

	read_count = libodraw_handle_read_buffer_from_run_out(
	              internal_handle,
	              buffer,
	              16,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases
	 */
	read_count = libodraw_handle_read_buffer_from_run_out(
	              NULL,
	              buffer,
	              16,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_handle_read_buffer_from_lead_out function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_read_buffer_from_lead_out(
      libodraw_handle_t *handle )
{
	uint8_t buffer[ 128 ];

	libcerror_error_t *error                    = NULL;
	libodraw_internal_handle_t *internal_handle = NULL;
	ssize_t read_count                          = 0;

	/* The test handle does not contain lead-outs
	 */
	internal_handle = (libodraw_internal_handle_t *) handle;

	read_count = libodraw_handle_read_buffer_from_lead_out(
	              internal_handle,
	              buffer,
	              16,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases
	 */
	read_count = libodraw_handle_read_buffer_from_lead_out(
	              NULL,
	              buffer,
	              16,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_handle_read_buffer_from_unspecified_sector function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_read_buffer_from_unspecified_sector(
      libodraw_handle_t *handle )
{
	uint8_t buffer[ 128 ];

	libcerror_error_t *error                    = NULL;
	libodraw_internal_handle_t *internal_handle = NULL;
	ssize_t read_count                          = 0;

	/* The test handle does not contain an unspecified range
	 * before the first track
	 */
	internal_handle = (libodraw_internal_handle_t *) handle;

	read_count = libodraw_handle_read_buffer_from_unspecified_sector(
	              internal_handle,
	              buffer,
	              16,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases
	 */
	read_count = libodraw_handle_read_buffer_from_unspecified_sector(
	              NULL,
	              buffer,
	              16,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_handle_get_track_at_offset function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_get_track_at_offset(
      libodraw_handle_t *handle )
{
	libcerror_error_t *error                    = NULL;
	libodraw_internal_handle_t *internal_handle = NULL;
	libodraw_track_value_t *track_value         = NULL;
	off64_t track_offset                        = 0;
	size64_t size                               = 0;
	int number_of_tracks                        = 0;
	int track_index                             = 0;
	int result                                  = 0;

	/* Test regular cases
	 */
	internal_handle = (libodraw_internal_handle_t *) handle;

	result = libodraw_handle_get_track_at_offset(
	          internal_handle,
	          0,
	          &track_index,
	          &track_value,
	          &track_offset,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "track_index",
	 track_index,
	 0 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "track_value",
	 track_value );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "track_offset",
	 track_offset,
	 (int64_t) 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* An offset beyond the last track does not match a track
	 */
	size = 0;

	result = libodraw_handle_get_media_size(
	          handle,
	          &size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_get_number_of_tracks(
	          handle,
	          &number_of_tracks,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_get_track_at_offset(
	          internal_handle,
	          (off64_t) size,
	          &track_index,
	          &track_value,
	          &track_offset,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "track_index",
	 track_index,
	 number_of_tracks );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "track_value",
	 track_value );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "track_offset",
	 track_offset,
	 (int64_t) 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_get_track_at_offset(
	          NULL,
	          0,
	          &track_index,
	          &track_value,
	          &track_offset,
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

	result = libodraw_handle_get_track_at_offset(
	          internal_handle,
	          0,
	          NULL,
	          &track_value,
	          &track_offset,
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

	result = libodraw_handle_get_track_at_offset(
	          internal_handle,
	          0,
	          &track_index,
	          NULL,
	          &track_offset,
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

	result = libodraw_handle_get_track_at_offset(
	          internal_handle,
	          0,
	          &track_index,
	          &track_value,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_handle_get_run_out_at_offset function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_get_run_out_at_offset(
      libodraw_handle_t *handle )
{
	libcerror_error_t *error                      = NULL;
	libodraw_internal_handle_t *internal_handle   = NULL;
	libodraw_sector_range_t *run_out_sector_range = NULL;
	off64_t run_out_offset                        = 0;
	int run_out_index                             = 0;
	int result                                    = 0;

	/* The test handle does not contain run-outs
	 */
	internal_handle = (libodraw_internal_handle_t *) handle;

	result = libodraw_handle_get_run_out_at_offset(
	          internal_handle,
	          0,
	          &run_out_index,
	          &run_out_sector_range,
	          &run_out_offset,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "run_out_index",
	 run_out_index,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "run_out_sector_range",
	 run_out_sector_range );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "run_out_offset",
	 run_out_offset,
	 (int64_t) 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_get_run_out_at_offset(
	          NULL,
	          0,
	          &run_out_index,
	          &run_out_sector_range,
	          &run_out_offset,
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

	result = libodraw_handle_get_run_out_at_offset(
	          internal_handle,
	          0,
	          NULL,
	          &run_out_sector_range,
	          &run_out_offset,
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

	result = libodraw_handle_get_run_out_at_offset(
	          internal_handle,
	          0,
	          &run_out_index,
	          NULL,
	          &run_out_offset,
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

	result = libodraw_handle_get_run_out_at_offset(
	          internal_handle,
	          0,
	          &run_out_index,
	          &run_out_sector_range,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_handle_get_lead_out_at_offset function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_get_lead_out_at_offset(
      libodraw_handle_t *handle )
{
	libcerror_error_t *error                       = NULL;
	libodraw_internal_handle_t *internal_handle    = NULL;
	libodraw_sector_range_t *lead_out_sector_range = NULL;
	off64_t lead_out_offset                        = 0;
	int lead_out_index                             = 0;
	int result                                     = 0;

	/* The test handle does not contain lead-outs
	 */
	internal_handle = (libodraw_internal_handle_t *) handle;

	result = libodraw_handle_get_lead_out_at_offset(
	          internal_handle,
	          0,
	          &lead_out_index,
	          &lead_out_sector_range,
	          &lead_out_offset,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "lead_out_index",
	 lead_out_index,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "lead_out_sector_range",
	 lead_out_sector_range );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "lead_out_offset",
	 lead_out_offset,
	 (int64_t) 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_get_lead_out_at_offset(
	          NULL,
	          0,
	          &lead_out_index,
	          &lead_out_sector_range,
	          &lead_out_offset,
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

	result = libodraw_handle_get_lead_out_at_offset(
	          internal_handle,
	          0,
	          NULL,
	          &lead_out_sector_range,
	          &lead_out_offset,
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

	result = libodraw_handle_get_lead_out_at_offset(
	          internal_handle,
	          0,
	          &lead_out_index,
	          NULL,
	          &lead_out_offset,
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

	result = libodraw_handle_get_lead_out_at_offset(
	          internal_handle,
	          0,
	          &lead_out_index,
	          &lead_out_sector_range,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_handle_set_media_values function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_set_media_values(
      libodraw_handle_t *handle )
{
	libcerror_error_t *error        = NULL;
	libodraw_handle_t *fresh_handle = NULL;
	int result                      = 0;

	/* Test regular cases
	 */
	result = libodraw_handle_set_media_values(
	          (libodraw_internal_handle_t *) handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_set_media_values(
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

	result = libodraw_handle_initialize(
	          &fresh_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "fresh_handle",
	 fresh_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_set_media_values(
	          (libodraw_internal_handle_t *) fresh_handle,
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

	result = libodraw_handle_free(
	          &fresh_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "fresh_handle",
	 fresh_handle );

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
	if( fresh_handle != NULL )
	{
		libodraw_handle_free(
		 &fresh_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_internal_handle_get_basename function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_internal_handle_get_basename(
      libodraw_handle_t *handle )
{
	char basename[ 256 ];

	libcerror_error_t *error = NULL;
	int basename_is_set      = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libodraw_internal_handle_get_basename(
	          (libodraw_internal_handle_t *) handle,
	          basename,
	          256,
	          &error );

	ODRAW_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	basename_is_set = result;

	/* Test error cases
	 */
	result = libodraw_internal_handle_get_basename(
	          NULL,
	          basename,
	          256,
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

	result = libodraw_internal_handle_get_basename(
	          (libodraw_internal_handle_t *) handle,
	          NULL,
	          256,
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

	if( basename_is_set != 0 )
	{
		result = libodraw_internal_handle_get_basename(
		          (libodraw_internal_handle_t *) handle,
		          basename,
		          1,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_internal_handle_set_basename function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_internal_handle_set_basename(
      libodraw_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	size_t basename_size     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libodraw_internal_handle_set_basename(
	          (libodraw_internal_handle_t *) handle,
	          "test_basename",
	          13,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_internal_handle_get_basename_size(
	          (libodraw_internal_handle_t *) handle,
	          &basename_size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_SIZE(
	 "basename_size",
	 basename_size,
	 (size_t) 14 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Setting the basename again replaces it
	 */
	result = libodraw_internal_handle_set_basename(
	          (libodraw_internal_handle_t *) handle,
	          "another_basename",
	          16,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_internal_handle_get_basename_size(
	          (libodraw_internal_handle_t *) handle,
	          &basename_size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_SIZE(
	 "basename_size",
	 basename_size,
	 (size_t) 17 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_internal_handle_set_basename(
	          NULL,
	          "test_basename",
	          13,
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

	result = libodraw_internal_handle_set_basename(
	          (libodraw_internal_handle_t *) handle,
	          NULL,
	          13,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libodraw_internal_handle_get_basename_wide function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_internal_handle_get_basename_wide(
      libodraw_handle_t *handle )
{
	wchar_t basename[ 256 ];

	libcerror_error_t *error = NULL;
	int basename_is_set      = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libodraw_internal_handle_get_basename_wide(
	          (libodraw_internal_handle_t *) handle,
	          basename,
	          256,
	          &error );

	ODRAW_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	basename_is_set = result;

	/* Test error cases
	 */
	result = libodraw_internal_handle_get_basename_wide(
	          NULL,
	          basename,
	          256,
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

	result = libodraw_internal_handle_get_basename_wide(
	          (libodraw_internal_handle_t *) handle,
	          NULL,
	          256,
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

	if( basename_is_set != 0 )
	{
		result = libodraw_internal_handle_get_basename_wide(
		          (libodraw_internal_handle_t *) handle,
		          basename,
		          1,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_internal_handle_set_basename_wide function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_internal_handle_set_basename_wide(
      libodraw_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	size_t basename_size     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libodraw_internal_handle_set_basename_wide(
	          (libodraw_internal_handle_t *) handle,
	          L"test_basename",
	          13,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_internal_handle_get_basename_size_wide(
	          (libodraw_internal_handle_t *) handle,
	          &basename_size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_SIZE(
	 "basename_size",
	 basename_size,
	 (size_t) 14 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Setting the basename again replaces it
	 */
	result = libodraw_internal_handle_set_basename_wide(
	          (libodraw_internal_handle_t *) handle,
	          L"another_basename",
	          16,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_internal_handle_get_basename_size_wide(
	          (libodraw_internal_handle_t *) handle,
	          &basename_size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_SIZE(
	 "basename_size",
	 basename_size,
	 (size_t) 17 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_internal_handle_set_basename_wide(
	          NULL,
	          L"test_basename",
	          13,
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

	result = libodraw_internal_handle_set_basename_wide(
	          (libodraw_internal_handle_t *) handle,
	          NULL,
	          13,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

#endif /* defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT ) */

/* Tests the libodraw_handle_get_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_get_ascii_codepage(
     libodraw_handle_t *handle )
{
	libcerror_error_t *error  = NULL;
	int ascii_codepage        = 0;
	int ascii_codepage_is_set = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libodraw_handle_get_ascii_codepage(
	          handle,
	          &ascii_codepage,
	          &error );

	ODRAW_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	ascii_codepage_is_set = result;

	/* Test error cases
	 */
	result = libodraw_handle_get_ascii_codepage(
	          NULL,
	          &ascii_codepage,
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

	if( ascii_codepage_is_set != 0 )
	{
		result = libodraw_handle_get_ascii_codepage(
		          handle,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_handle_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_set_ascii_codepage(
     libodraw_handle_t *handle )
{
	int supported_codepages[ 15 ] = {
		LIBODRAW_CODEPAGE_ASCII,
		LIBODRAW_CODEPAGE_WINDOWS_874,
		LIBODRAW_CODEPAGE_WINDOWS_932,
		LIBODRAW_CODEPAGE_WINDOWS_936,
		LIBODRAW_CODEPAGE_WINDOWS_949,
		LIBODRAW_CODEPAGE_WINDOWS_950,
		LIBODRAW_CODEPAGE_WINDOWS_1250,
		LIBODRAW_CODEPAGE_WINDOWS_1251,
		LIBODRAW_CODEPAGE_WINDOWS_1252,
		LIBODRAW_CODEPAGE_WINDOWS_1253,
		LIBODRAW_CODEPAGE_WINDOWS_1254,
		LIBODRAW_CODEPAGE_WINDOWS_1255,
		LIBODRAW_CODEPAGE_WINDOWS_1256,
		LIBODRAW_CODEPAGE_WINDOWS_1257,
		LIBODRAW_CODEPAGE_WINDOWS_1258 };

	int unsupported_codepages[ 17 ] = {
		LIBODRAW_CODEPAGE_ISO_8859_1,
		LIBODRAW_CODEPAGE_ISO_8859_2,
		LIBODRAW_CODEPAGE_ISO_8859_3,
		LIBODRAW_CODEPAGE_ISO_8859_4,
		LIBODRAW_CODEPAGE_ISO_8859_5,
		LIBODRAW_CODEPAGE_ISO_8859_6,
		LIBODRAW_CODEPAGE_ISO_8859_7,
		LIBODRAW_CODEPAGE_ISO_8859_8,
		LIBODRAW_CODEPAGE_ISO_8859_9,
		LIBODRAW_CODEPAGE_ISO_8859_10,
		LIBODRAW_CODEPAGE_ISO_8859_11,
		LIBODRAW_CODEPAGE_ISO_8859_13,
		LIBODRAW_CODEPAGE_ISO_8859_14,
		LIBODRAW_CODEPAGE_ISO_8859_15,
		LIBODRAW_CODEPAGE_ISO_8859_16,
		LIBODRAW_CODEPAGE_KOI8_R,
		LIBODRAW_CODEPAGE_KOI8_U };

	libcerror_error_t *error = NULL;
	int codepage             = 0;
	int index                = 0;
	int result               = 0;

	/* Test set ASCII codepage
	 */
	for( index = 0;
	     index < 15;
	     index++ )
	{
		codepage = supported_codepages[ index ];

		result = libodraw_handle_set_ascii_codepage(
		          handle,
		          codepage,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ODRAW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libodraw_handle_set_ascii_codepage(
	          NULL,
	          LIBODRAW_CODEPAGE_ASCII,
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

	for( index = 0;
	     index < 17;
	     index++ )
	{
		codepage = unsupported_codepages[ index ];

		result = libodraw_handle_set_ascii_codepage(
		          handle,
		          codepage,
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
	}
	/* Clean up
	 */
	result = libodraw_handle_set_ascii_codepage(
	          handle,
	          LIBODRAW_CODEPAGE_WINDOWS_1252,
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

/* Tests the libodraw_handle_get_number_of_data_files function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_get_number_of_data_files(
     libodraw_handle_t *handle )
{
	libcerror_error_t *error        = NULL;
	int number_of_data_files        = 0;
	int number_of_data_files_is_set = 0;
	int result                      = 0;

	/* Test regular cases
	 */
	result = libodraw_handle_get_number_of_data_files(
	          handle,
	          &number_of_data_files,
	          &error );

	ODRAW_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_data_files_is_set = result;

	/* Test error cases
	 */
	result = libodraw_handle_get_number_of_data_files(
	          NULL,
	          &number_of_data_files,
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

	if( number_of_data_files_is_set != 0 )
	{
		result = libodraw_handle_get_number_of_data_files(
		          handle,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_handle_get_media_size function
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_get_media_size(
     void )
{
	libcerror_error_t *error      = NULL;
	libodraw_handle_t *handle     = NULL;
	size64_t media_size           = 0;
	int result                    = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "media_size",
	 (int) media_size,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_get_media_size(
	          NULL,
	          &media_size,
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

	result = libodraw_handle_get_media_size(
	          handle,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_get_bytes_per_sector function
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_get_bytes_per_sector(
     void )
{
	libcerror_error_t *error             = NULL;
	libodraw_handle_t *handle            = NULL;
	uint32_t bytes_per_sector            = 0;
	int result                           = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_get_bytes_per_sector(
	          handle,
	          &bytes_per_sector,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "bytes_per_sector",
	 (int) bytes_per_sector,
	 2048 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_get_bytes_per_sector(
	          NULL,
	          &bytes_per_sector,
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

	result = libodraw_handle_get_bytes_per_sector(
	          handle,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_set_bytes_per_sector function
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_set_bytes_per_sector(
     void )
{
	libcerror_error_t *error             = NULL;
	libodraw_handle_t *handle            = NULL;
	uint32_t bytes_per_sector            = 0;
	int result                           = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_set_bytes_per_sector(
	          handle,
	          2048,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_get_bytes_per_sector(
	          handle,
	          &bytes_per_sector,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "bytes_per_sector",
	 (int) bytes_per_sector,
	 2048 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_set_bytes_per_sector(
	          NULL,
	          2048,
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

	result = libodraw_handle_set_bytes_per_sector(
	          handle,
	          2352,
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

	result = libodraw_handle_set_bytes_per_sector(
	          handle,
	          0,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_get_number_of_sectors function
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_get_number_of_sectors(
     void )
{
	libcerror_error_t *error                   = NULL;
	libodraw_handle_t *handle                  = NULL;
	uint64_t number_of_sectors                 = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_get_number_of_sectors(
	          handle,
	          &number_of_sectors,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_sectors",
	 (int) number_of_sectors,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_get_number_of_sectors(
	          NULL,
	          &number_of_sectors,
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

	result = libodraw_handle_get_number_of_sectors(
	          handle,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_get_number_of_sessions function
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_get_number_of_sessions(
     void )
{
	libcerror_error_t *error                   = NULL;
	libodraw_handle_t *handle                  = NULL;
	int number_of_sessions                     = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_get_number_of_sessions(
	          handle,
	          &number_of_sessions,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_sessions",
	 number_of_sessions,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_get_number_of_sessions(
	          NULL,
	          &number_of_sessions,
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

	result = libodraw_handle_get_number_of_sessions(
	          handle,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_append_session function
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_append_session(
     void )
{
	libcerror_error_t *error                   = NULL;
	libodraw_handle_t *handle                  = NULL;
	int number_of_sessions                     = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_append_session(
	          handle,
	          150,
	          23520,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_get_number_of_sessions(
	          handle,
	          &number_of_sessions,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_sessions",
	 number_of_sessions,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_append_session(
	          NULL,
	          150,
	          23520,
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

	result = libodraw_handle_append_session(
	          handle,
	          (uint64_t) INT64_MAX + 1,
	          23520,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_get_session function
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_get_session(
     void )
{
	libcerror_error_t *error   = NULL;
	libodraw_handle_t *handle  = NULL;
	uint64_t number_of_sectors = 0;
	uint64_t start_sector      = 0;
	int result                 = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_append_session(
	          handle,
	          150,
	          23520,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_get_session(
	          handle,
	          0,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "start_sector",
	 (int) start_sector,
	 150 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_sectors",
	 (int) number_of_sectors,
	 23520 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_get_session(
	          NULL,
	          0,
	          &start_sector,
	          &number_of_sectors,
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

	result = libodraw_handle_get_session(
	          handle,
	          1,
	          &start_sector,
	          &number_of_sectors,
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

	result = libodraw_handle_get_session(
	          handle,
	          0,
	          NULL,
	          &number_of_sectors,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_get_number_of_lead_outs function
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_get_number_of_lead_outs(
     void )
{
	libcerror_error_t *error               = NULL;
	libodraw_handle_t *handle              = NULL;
	int number_of_lead_outs                = 0;
	int result                             = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_get_number_of_lead_outs(
	          handle,
	          &number_of_lead_outs,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_lead_outs",
	 number_of_lead_outs,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_get_number_of_lead_outs(
	          NULL,
	          &number_of_lead_outs,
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

	result = libodraw_handle_get_number_of_lead_outs(
	          handle,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_append_lead_out function
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_append_lead_out(
     void )
{
	libcerror_error_t *error               = NULL;
	libodraw_handle_t *handle              = NULL;
	int number_of_lead_outs                = 0;
	int result                             = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_append_lead_out(
	          handle,
	          150,
	          4500,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_get_number_of_lead_outs(
	          handle,
	          &number_of_lead_outs,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_lead_outs",
	 number_of_lead_outs,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_append_lead_out(
	          NULL,
	          150,
	          4500,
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

	result = libodraw_handle_append_lead_out(
	          handle,
	          (uint64_t) INT64_MAX + 1,
	          4500,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_get_lead_out function
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_get_lead_out(
     void )
{
	libcerror_error_t *error   = NULL;
	libodraw_handle_t *handle  = NULL;
	uint64_t number_of_sectors = 0;
	uint64_t start_sector      = 0;
	int result                 = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_append_lead_out(
	          handle,
	          150,
	          4500,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_get_lead_out(
	          handle,
	          0,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "start_sector",
	 (int) start_sector,
	 150 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_sectors",
	 (int) number_of_sectors,
	 4500 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_get_lead_out(
	          NULL,
	          0,
	          &start_sector,
	          &number_of_sectors,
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

	result = libodraw_handle_get_lead_out(
	          handle,
	          1,
	          &start_sector,
	          &number_of_sectors,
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

	result = libodraw_handle_get_lead_out(
	          handle,
	          0,
	          NULL,
	          &number_of_sectors,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_get_number_of_tracks function
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_get_number_of_tracks(
     void )
{
	libcerror_error_t *error               = NULL;
	libodraw_handle_t *handle              = NULL;
	int number_of_tracks                   = 0;
	int result                             = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_get_number_of_tracks(
	          handle,
	          &number_of_tracks,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_tracks",
	 number_of_tracks,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_get_number_of_tracks(
	          NULL,
	          &number_of_tracks,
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

	result = libodraw_handle_get_number_of_tracks(
	          handle,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_append_track function
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_append_track(
     void )
{
	libcerror_error_t *error               = NULL;
	libodraw_handle_t *handle              = NULL;
	int number_of_tracks                   = 0;
	int result                             = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_append_track(
	          handle,
	          150,
	          23520,
	          LIBODRAW_TRACK_TYPE_AUDIO,
	          0,
	          0,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_get_number_of_tracks(
	          handle,
	          &number_of_tracks,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_tracks",
	 number_of_tracks,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_append_track(
	          NULL,
	          150,
	          23520,
	          LIBODRAW_TRACK_TYPE_AUDIO,
	          0,
	          0,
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

	result = libodraw_handle_append_track(
	          handle,
	          150,
	          23520,
	          (uint8_t) 128,
	          0,
	          0,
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

	result = libodraw_handle_append_track(
	          handle,
	          150,
	          23520,
	          LIBODRAW_TRACK_TYPE_AUDIO,
	          -1,
	          0,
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

	result = libodraw_handle_append_track(
	          handle,
	          150,
	          23520,
	          LIBODRAW_TRACK_TYPE_AUDIO,
	          0,
	          250,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_get_track function
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_get_track(
     void )
{
	libcerror_error_t *error        = NULL;
	libodraw_handle_t *handle       = NULL;
	uint64_t data_file_start_sector = 0;
	uint64_t number_of_sectors      = 0;
	uint64_t start_sector           = 0;
	uint8_t type                    = 0;
	int data_file_index             = 0;
	int result                      = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_append_track(
	          handle,
	          150,
	          23520,
	          LIBODRAW_TRACK_TYPE_AUDIO,
	          0,
	          150,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_get_track(
	          handle,
	          0,
	          &start_sector,
	          &number_of_sectors,
	          &type,
	          &data_file_index,
	          &data_file_start_sector,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "start_sector",
	 (int) start_sector,
	 150 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_sectors",
	 (int) number_of_sectors,
	 23520 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "type",
	 (int) type,
	 (int) LIBODRAW_TRACK_TYPE_AUDIO );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "data_file_index",
	 data_file_index,
	 0 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "data_file_start_sector",
	 (int) data_file_start_sector,
	 150 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_get_track(
	          NULL,
	          0,
	          &start_sector,
	          &number_of_sectors,
	          &type,
	          &data_file_index,
	          &data_file_start_sector,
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

	result = libodraw_handle_get_track(
	          handle,
	          1,
	          &start_sector,
	          &number_of_sectors,
	          &type,
	          &data_file_index,
	          &data_file_start_sector,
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

	result = libodraw_handle_get_track(
	          handle,
	          0,
	          NULL,
	          &number_of_sectors,
	          &type,
	          &data_file_index,
	          &data_file_start_sector,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_set_maximum_number_of_open_handles function
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_set_maximum_number_of_open_handles(
     void )
{
	libcerror_error_t *error       = NULL;
	libodraw_handle_t *handle      = NULL;
	int result                     = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_set_maximum_number_of_open_handles(
	          handle,
	          2,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_set_maximum_number_of_open_handles(
	          NULL,
	          2,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_append_data_file function
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_append_data_file(
     void )
{
	libcerror_error_t *error               = NULL;
	libodraw_handle_t *handle              = NULL;
	int number_of_data_files               = 0;
	int result                             = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_append_data_file(
	          handle,
	          "data.bin",
	          8,
	          LIBODRAW_FILE_TYPE_BINARY,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_get_number_of_data_files(
	          handle,
	          &number_of_data_files,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_data_files",
	 number_of_data_files,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_append_data_file(
	          NULL,
	          "data.bin",
	          8,
	          LIBODRAW_FILE_TYPE_BINARY,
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

	result = libodraw_handle_append_data_file(
	          handle,
	          NULL,
	          8,
	          LIBODRAW_FILE_TYPE_BINARY,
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

	result = libodraw_handle_append_data_file(
	          handle,
	          "data.bin",
	          8,
	          (uint8_t) 128,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libodraw_handle_append_data_file_wide function
 * Returns 1 if successful or -1 on error
 */
#if defined( HAVE_WIDE_CHARACTER_TYPE )
int odraw_test_handle_append_data_file_wide(
     void )
{
	libcerror_error_t *error               = NULL;
	libodraw_handle_t *handle              = NULL;
	int number_of_data_files               = 0;
	int result                             = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_append_data_file_wide(
	          handle,
	          L"data.bin",
	          8,
	          LIBODRAW_FILE_TYPE_BINARY,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_get_number_of_data_files(
	          handle,
	          &number_of_data_files,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_data_files",
	 number_of_data_files,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_append_data_file_wide(
	          NULL,
	          L"data.bin",
	          8,
	          LIBODRAW_FILE_TYPE_BINARY,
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

	result = libodraw_handle_append_data_file_wide(
	          handle,
	          NULL,
	          8,
	          LIBODRAW_FILE_TYPE_BINARY,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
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
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libodraw_handle_get_data_file function
 * Returns 1 if successful or -1 on error
 */
int odraw_test_handle_get_data_file(
     void )
{
	libcerror_error_t *error               = NULL;
	libodraw_handle_t *handle              = NULL;
	libodraw_data_file_t *data_file        = NULL;
	int result                             = 0;

	/* Initialize test
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_handle_append_data_file(
	          handle,
	          "data.bin",
	          8,
	          LIBODRAW_FILE_TYPE_BINARY,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libodraw_handle_get_data_file(
	          handle,
	          0,
	          &data_file,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "data_file",
	 data_file );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_data_file_free(
	          &data_file,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "data_file",
	 data_file );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_handle_get_data_file(
	          NULL,
	          0,
	          &data_file,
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

	result = libodraw_handle_get_data_file(
	          handle,
	          1,
	          &data_file,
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

	result = libodraw_handle_get_data_file(
	          handle,
	          0,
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

	/* Clean up
	 */
	result = libodraw_handle_free(
	          &handle,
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
	if( data_file != NULL )
	{
		libodraw_data_file_free(
		 &data_file,
		 NULL );
	}
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )

/* Helper to append a run-out sector range to an internal handle
 * Returns 1 if successful or -1 on error
 */
static int odraw_test_handle_append_run_out(
            libodraw_internal_handle_t *internal_handle,
            uint64_t start_sector,
            uint64_t number_of_sectors,
            libcerror_error_t **error )
{
	libodraw_sector_range_t *sector_range = NULL;
	int entry_index                       = 0;

	if( libodraw_sector_range_initialize(
	     &sector_range,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libodraw_sector_range_set(
	     sector_range,
	     start_sector,
	     number_of_sectors,
	     error ) != 1 )
	{
		libodraw_sector_range_free(
		 &sector_range,
		 NULL );

		return( -1 );
	}
	if( libcdata_array_append_entry(
	     internal_handle->run_outs_array,
	     &entry_index,
	     (intptr_t *) sector_range,
	     error ) != 1 )
	{
		libodraw_sector_range_free(
		 &sector_range,
		 NULL );

		return( -1 );
	}
	return( 1 );
}

/* Tests reading across synthetic track, run-out, lead-out, and unspecified ranges
 * Returns 1 if successful or 0 if not
 */
int odraw_test_handle_read_synthetic_ranges(
     void )
{
	uint8_t read_buffer[ 4096 ];
	char narrow_basename[ 64 ];
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	wchar_t wide_basename[ 64 ];
#endif

	libbfio_handle_t *data_file0_io_handle      = NULL;
	libbfio_handle_t *data_file1_io_handle      = NULL;
	libbfio_handle_t *toc_file_io_handle        = NULL;
	libbfio_pool_t *file_io_pool                = NULL;
	libcerror_error_t *error                    = NULL;
	libodraw_handle_t *handle                   = NULL;
	libodraw_internal_handle_t *internal_handle = NULL;
	libodraw_io_handle_t *saved_io_handle       = NULL;
	libodraw_sector_range_t *sector_range       = NULL;
	libodraw_track_value_t *track_value         = NULL;
	uint8_t *file0_data                         = NULL;
	uint8_t *file1_data                         = NULL;
	void *memset_result                         = NULL;
	off64_t offset                              = 0;
	off64_t range_offset                        = 0;
	size64_t media_size                         = 0;
	size_t basename_size                        = 0;
	ssize_t read_count                          = 0;
	uint32_t sector_index                       = 0;
	int range_index                             = 0;
	int result                                  = 0;

#if defined( HAVE_ODRAW_TEST_MEMORY )
	int test_number                             = 0;
#endif

	/* File 0: 9 sectors of 2048 bytes (tracks/run-out/unspecified/lead-out)
	 * File 1: 8 sectors of 2352 bytes (MODE1/2352 tracks + run-out + unspecified + lead-out)
	 */
	file0_data = (uint8_t *) memory_allocate(
	                          sizeof( uint8_t ) * 9 * 2048 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file0_data",
	 file0_data );

	memset_result = memory_set(
	                 file0_data,
	                 0x41,
	                 9 * 2048 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	file1_data = (uint8_t *) memory_allocate(
	                          sizeof( uint8_t ) * 8 * 2352 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file1_data",
	 file1_data );

	memset_result = memory_set(
	                 file1_data,
	                 0,
	                 8 * 2352 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	for( sector_index = 0;
	     sector_index < 8;
	     sector_index++ )
	{
		file1_data[ ( sector_index * 2352 ) + 0 ]  = 0x00;
		file1_data[ ( sector_index * 2352 ) + 1 ]  = 0xff;
		file1_data[ ( sector_index * 2352 ) + 2 ]  = 0xff;
		file1_data[ ( sector_index * 2352 ) + 3 ]  = 0xff;
		file1_data[ ( sector_index * 2352 ) + 4 ]  = 0xff;
		file1_data[ ( sector_index * 2352 ) + 5 ]  = 0xff;
		file1_data[ ( sector_index * 2352 ) + 6 ]  = 0xff;
		file1_data[ ( sector_index * 2352 ) + 7 ]  = 0xff;
		file1_data[ ( sector_index * 2352 ) + 8 ]  = 0xff;
		file1_data[ ( sector_index * 2352 ) + 9 ]  = 0xff;
		file1_data[ ( sector_index * 2352 ) + 10 ] = 0xff;
		file1_data[ ( sector_index * 2352 ) + 11 ] = 0x00;
		file1_data[ ( sector_index * 2352 ) + 15 ] = 0x01;

		memset_result = memory_set(
		                 &( file1_data[ ( sector_index * 2352 ) + 16 ] ),
		                 (int) ( 0x50 + sector_index ),
		                 2048 );

		ODRAW_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );
	}
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_handle = (libodraw_internal_handle_t *) handle;

	/* Test basename getters when basename is NULL (returns 0)
	 */
	result = libodraw_internal_handle_get_basename_size(
	          internal_handle,
	          &basename_size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libodraw_internal_handle_get_basename(
	          internal_handle,
	          narrow_basename,
	          64,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	result = libodraw_internal_handle_get_basename_size_wide(
	          internal_handle,
	          &basename_size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libodraw_internal_handle_get_basename_wide(
	          internal_handle,
	          wide_basename,
	          64,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wide basename conversion with non-zero codepage
	 */
	libclocale_codepage = LIBCLOCALE_CODEPAGE_WINDOWS_1252;

	result = libodraw_internal_handle_set_basename_wide(
	          internal_handle,
	          L"dir/base",
	          8,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_internal_handle_get_basename_size_wide(
	          internal_handle,
	          &basename_size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_internal_handle_get_basename_wide(
	          internal_handle,
	          wide_basename,
	          64,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libclocale_codepage = 0;

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Test append_data_file / append_data_file_wide with unsupported type
	 */
	result = libodraw_handle_append_data_file(
	          handle,
	          "bad.bin",
	          7,
	          (uint8_t) 0xff,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	result = libodraw_handle_append_data_file_wide(
	          handle,
	          L"bad.bin",
	          7,
	          (uint8_t) 0xff,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Test error cases on open / open_wide (write access, missing file, already open)
	 */
	result = libodraw_handle_open(
	          handle,
	          "nonexistent_odraw_test.cue",
	          LIBODRAW_OPEN_WRITE,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libodraw_handle_open(
	          handle,
	          "nonexistent_odraw_test.cue",
	          0,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libodraw_handle_open(
	          handle,
	          "dir/nonexistent_odraw_test.cue",
	          LIBODRAW_OPEN_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	result = libodraw_handle_open_wide(
	          handle,
	          L"nonexistent_odraw_test.cue",
	          LIBODRAW_OPEN_WRITE,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libodraw_handle_open_wide(
	          handle,
	          L"nonexistent_odraw_test.cue",
	          0,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libodraw_handle_open_wide(
	          handle,
	          L"dir/nonexistent_odraw_test.cue",
	          LIBODRAW_OPEN_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Test open_read with invalid CUE and with abort set
	 */
	result = odraw_test_open_file_io_handle(
	          &toc_file_io_handle,
	          (uint8_t *) "FILE \"\" BINARY\n",
	          15,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_open_file_io_handle(
	          handle,
	          toc_file_io_handle,
	          LIBODRAW_OPEN_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = odraw_test_close_file_io_handle(
	          &toc_file_io_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test open_file_io_handle when abort was signaled
	 */
	result = libodraw_handle_signal_abort(
	          handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Open dummy TOC handle via memory range
	 */
	result = odraw_test_open_file_io_handle(
	          &toc_file_io_handle,
	          (uint8_t *) "FILE \"f0.bin\" BINARY\nTRACK 01 MODE1/2048\nINDEX 01 00:00:00\n",
	          59,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_open_file_io_handle(
	          handle,
	          toc_file_io_handle,
	          LIBODRAW_OPEN_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open / open_wide when handle is already open
	 */
	result = libodraw_handle_open(
	          handle,
	          "already_open.cue",
	          LIBODRAW_OPEN_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	result = libodraw_handle_open_wide(
	          handle,
	          L"already_open.cue",
	          LIBODRAW_OPEN_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Test open_data_files with path separator in data file name (triggers missing file path)
	 */
	result = libodraw_handle_append_data_file(
	          handle,
	          "sub/nonexistent.bin",
	          19,
	          LIBODRAW_FILE_TYPE_BINARY_LITTLE_ENDIAN,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_open_data_files(
	          handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open_data_file_io_handle access flag errors
	 */
	internal_handle->access_flags = 0;

	result = libodraw_handle_open_data_file_io_handle(
	          internal_handle,
	          0,
	          toc_file_io_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal_handle->access_flags = LIBODRAW_ACCESS_FLAG_WRITE;

	result = libodraw_handle_open_data_file_io_handle(
	          internal_handle,
	          0,
	          toc_file_io_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal_handle->access_flags = LIBODRAW_ACCESS_FLAG_READ;

	/* Close and re-populate with synthetic multi-range layout
	 */
	result = libodraw_handle_close(
	          handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = odraw_test_close_file_io_handle(
	          &toc_file_io_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Re-open minimal CUE so toc_file_io_handle is active, then add ranges
	 */
	result = odraw_test_open_file_io_handle(
	          &toc_file_io_handle,
	          (uint8_t *) "CD_ROM\n",
	          7,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_open_file_io_handle(
	          handle,
	          toc_file_io_handle,
	          LIBODRAW_OPEN_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Append 2 data files, 1 session (0 sectors -> computed by set_media_values),
	 * 4 tracks, 2 run-outs, 2 lead-outs, with unspecified gaps:
	 *  Sectors  0..2 : Track 0 (MODE1/2048, file 0, file_start=0)
	 *  Sectors  2..4 : Run-out 0 (immediately follows Track 0, file 0)
	 *  Sectors  4..5 : Unspecified gap 0 (file 0)
	 *  Sectors  5..7 : Track 1 (MODE1/2048, file 0, file_start=5)
	 *  Sectors  7..9 : Lead-out 0 (immediately follows Track 1, file 0)
	 *  Sectors  9..11: Track 2 (MODE1/2352, file 1, file_start=0)
	 *  Sectors 11..12: Run-out 1 (immediately follows Track 2, file 1)
	 *  Sectors 12..13: Unspecified gap 1 (file 1)
	 *  Sectors 13..15: Track 3 (MODE1/2352, file 1, file_start=4, number=0 -> computed)
	 *  Sectors 15..16: Lead-out 1 (immediately follows Track 3, file 1)
	 */
	result = libodraw_handle_append_data_file(
	          handle,
	          "f0.bin",
	          6,
	          LIBODRAW_FILE_TYPE_BINARY_LITTLE_ENDIAN,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_append_data_file(
	          handle,
	          "f1.bin",
	          6,
	          LIBODRAW_FILE_TYPE_BINARY_LITTLE_ENDIAN,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_append_session(
	          handle,
	          0,
	          0,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_append_track(
	          handle,
	          0,
	          2,
	          LIBODRAW_TRACK_TYPE_MODE1_2048,
	          0,
	          0,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = odraw_test_handle_append_run_out(
	          internal_handle,
	          2,
	          2,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_append_track(
	          handle,
	          5,
	          2,
	          LIBODRAW_TRACK_TYPE_MODE1_2048,
	          0,
	          5,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_append_lead_out(
	          handle,
	          7,
	          2,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_append_track(
	          handle,
	          9,
	          2,
	          LIBODRAW_TRACK_TYPE_MODE1_2352,
	          1,
	          0,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = odraw_test_handle_append_run_out(
	          internal_handle,
	          11,
	          1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_append_track(
	          handle,
	          13,
	          0,
	          LIBODRAW_TRACK_TYPE_MODE1_2352,
	          1,
	          4,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Build file IO pool with both memory ranges (unopened so pool manages open state)
	 */
	result = libbfio_pool_initialize(
	          &file_io_pool,
	          2,
	          2,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &data_file0_io_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          data_file0_io_handle,
	          file0_data,
	          9 * 2048,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &data_file1_io_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          data_file1_io_handle,
	          file1_data,
	          8 * 2352,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_set_handle(
	          file_io_pool,
	          0,
	          data_file0_io_handle,
	          LIBBFIO_ACCESS_FLAG_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	data_file0_io_handle = NULL;

	result = libbfio_pool_set_handle(
	          file_io_pool,
	          1,
	          data_file1_io_handle,
	          LIBBFIO_ACCESS_FLAG_READ,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	data_file1_io_handle = NULL;

	result = libodraw_handle_open_data_files_file_io_pool(
	          handle,
	          file_io_pool,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_maximum_number_of_open_handles with active pool
	 */
	result = libodraw_handle_set_maximum_number_of_open_handles(
	          handle,
	          4,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Refine track 3 to end at sector 15, add lead-out 1 (15..16)
	 * and trailing track 4 (16..17), and set media_size to 17 * 2048
	 */
	result = libcdata_array_get_entry_by_index(
	          internal_handle->tracks_array,
	          3,
	          (intptr_t **) &track_value,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_track_value_set(
	          track_value,
	          13,
	          2,
	          LIBODRAW_TRACK_TYPE_MODE1_2352,
	          1,
	          4,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_append_lead_out(
	          handle,
	          15,
	          1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_append_track(
	          handle,
	          16,
	          1,
	          LIBODRAW_TRACK_TYPE_MODE1_2352,
	          1,
	          7,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_handle->number_of_sectors = 17;
	internal_handle->media_size        = 17 * 2048;

	result = libodraw_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT64(
	 "media_size",
	 media_size,
	 (size64_t) 17 * 2048 );

	/* Read sequentially through ALL 17 sectors in 1024-byte chunks:
	 * exercises 2048-byte and 2352-byte tracks, run-outs, lead-outs, and unspecified gaps
	 */
	offset = 0;

	while( (size64_t) offset < media_size )
	{
		read_count = libodraw_handle_read_buffer(
		              handle,
		              read_buffer,
		              1024,
		              &error );

		ODRAW_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 1024 );

		ODRAW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		offset += read_count;
	}
	/* Read at EOF returns 0
	 */
	read_count = libodraw_handle_read_buffer(
	              handle,
	              read_buffer,
	              1024,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	/* Test seek_offset into every region (track, run-out, lead-out, unspecified)
	 */
	for( sector_index = 0;
	     sector_index < 17;
	     sector_index++ )
	{
		offset = libodraw_handle_seek_offset(
		          handle,
		          (off64_t) sector_index * 2048 + 16,
		          SEEK_SET,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (off64_t) sector_index * 2048 + 16 );

		read_count = libodraw_handle_read_buffer(
		              handle,
		              read_buffer,
		              64,
		              &error );

		ODRAW_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 64 );
	}
	/* Test get_run_out_at_offset / get_lead_out_at_offset / get_track_at_offset hits & misses
	 */
	result = libodraw_handle_get_run_out_at_offset(
	          internal_handle,
	          2 * 2048 + 10,
	          &range_index,
	          &sector_range,
	          &range_offset,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_get_run_out_at_offset(
	          internal_handle,
	          0,
	          &range_index,
	          &sector_range,
	          &range_offset,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libodraw_handle_get_lead_out_at_offset(
	          internal_handle,
	          7 * 2048 + 10,
	          &range_index,
	          &sector_range,
	          &range_offset,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_get_lead_out_at_offset(
	          internal_handle,
	          0,
	          &range_index,
	          &sector_range,
	          &range_offset,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libodraw_handle_get_track_at_offset(
	          internal_handle,
	          4 * 2048,
	          &range_index,
	          &track_value,
	          &range_offset,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test seek_offset error paths and SEEK_CUR / SEEK_END
	 */
	offset = libodraw_handle_seek_offset(
	          handle,
	          -1,
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libodraw_handle_seek_offset(
	          handle,
	          -1000000,
	          SEEK_CUR,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libodraw_handle_seek_offset(
	          handle,
	          -1000000,
	          SEEK_END,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libodraw_handle_seek_offset(
	          handle,
	          0,
	          -1,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	/* Test unsupported track type in read_buffer_from_track (CDG with 2352 bps)
	 */
	offset = libodraw_handle_seek_offset(
	          handle,
	          9 * 2048,
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 9 * 2048 );

	result = libcdata_array_get_entry_by_index(
	          internal_handle->tracks_array,
	          2,
	          (intptr_t **) &track_value,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	track_value->type = LIBODRAW_TRACK_TYPE_CDG;

	read_count = libodraw_handle_read_buffer_from_track(
	              internal_handle,
	              read_buffer,
	              64,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	track_value->type = LIBODRAW_TRACK_TYPE_MODE1_2352;

	/* Test zero-fill branch in run-out, lead-out, and unspecified when data file is shorter
	 * (temporarily increase data_file_start_sector beyond file1's 8 sectors)
	 */
	track_value->data_file_start_sector = 100;

	offset = libodraw_handle_seek_offset(
	          handle,
	          11 * 2048,
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 11 * 2048 );

	read_count = libodraw_handle_read_buffer_from_run_out(
	              internal_handle,
	              read_buffer,
	              64,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 64 );

	offset = libodraw_handle_seek_offset(
	          handle,
	          12 * 2048,
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 12 * 2048 );

	read_count = libodraw_handle_read_buffer_from_unspecified_sector(
	              internal_handle,
	              read_buffer,
	              64,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 64 );

	track_value->data_file_start_sector = 0;

	result = libcdata_array_get_entry_by_index(
	          internal_handle->tracks_array,
	          3,
	          (intptr_t **) &track_value,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	track_value->data_file_start_sector = 100;

	offset = libodraw_handle_seek_offset(
	          handle,
	          15 * 2048,
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 15 * 2048 );

	read_count = libodraw_handle_read_buffer_from_lead_out(
	              internal_handle,
	              read_buffer,
	              64,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 64 );

	track_value->data_file_start_sector = 4;

	/* Test error cases on read_buffer and set_media_values
	 */
	read_count = libodraw_handle_read_buffer(
	              handle,
	              read_buffer,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	internal_handle->current_offset = -1;

	read_count = libodraw_handle_read_buffer(
	              handle,
	              read_buffer,
	              64,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	internal_handle->current_offset = 0;

	/* Test error paths with missing io_handle and bytes_per_sector == 0
	 */
	saved_io_handle            = internal_handle->io_handle;
	internal_handle->io_handle = NULL;

	read_count = libodraw_handle_read_buffer(
	              handle,
	              read_buffer,
	              64,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libodraw_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	result = libodraw_handle_set_media_values(
	          internal_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libodraw_handle_get_bytes_per_sector(
	          handle,
	          &sector_index,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libodraw_handle_set_bytes_per_sector(
	          handle,
	          2048,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libodraw_handle_get_ascii_codepage(
	          handle,
	          &range_index,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libodraw_handle_set_ascii_codepage(
	          handle,
	          LIBODRAW_CODEPAGE_WINDOWS_1252,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = libodraw_handle_read_buffer_from_run_out(
	              internal_handle,
	              read_buffer,
	              64,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libodraw_handle_read_buffer_from_lead_out(
	              internal_handle,
	              read_buffer,
	              64,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libodraw_handle_read_buffer_from_unspecified_sector(
	              internal_handle,
	              read_buffer,
	              64,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libodraw_handle_read_buffer_from_track(
	              internal_handle,
	              read_buffer,
	              64,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	result = libodraw_handle_get_run_out_at_offset(
	          internal_handle,
	          0,
	          &range_index,
	          &sector_range,
	          &range_offset,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libodraw_handle_get_lead_out_at_offset(
	          internal_handle,
	          0,
	          &range_index,
	          &sector_range,
	          &range_offset,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libodraw_handle_get_track_at_offset(
	          internal_handle,
	          0,
	          &range_index,
	          &track_value,
	          &range_offset,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal_handle->io_handle                   = saved_io_handle;
	internal_handle->io_handle->bytes_per_sector = 0;

	read_count = libodraw_handle_read_buffer(
	              handle,
	              read_buffer,
	              64,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libodraw_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	result = libodraw_handle_set_media_values(
	          internal_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libodraw_handle_get_run_out_at_offset(
	          internal_handle,
	          0,
	          &range_index,
	          &sector_range,
	          &range_offset,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libodraw_handle_get_lead_out_at_offset(
	          internal_handle,
	          0,
	          &range_index,
	          &sector_range,
	          &range_offset,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libodraw_handle_get_track_at_offset(
	          internal_handle,
	          0,
	          &range_index,
	          &track_value,
	          &range_offset,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = libodraw_handle_read_buffer_from_run_out(
	              internal_handle,
	              read_buffer,
	              64,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libodraw_handle_read_buffer_from_lead_out(
	              internal_handle,
	              read_buffer,
	              64,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libodraw_handle_read_buffer_from_unspecified_sector(
	              internal_handle,
	              read_buffer,
	              64,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libodraw_handle_read_buffer_from_track(
	              internal_handle,
	              read_buffer,
	              64,
	              &error );

	ODRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	internal_handle->io_handle->bytes_per_sector = 2048;

#if defined( HAVE_ODRAW_TEST_MEMORY )

	/* Test malloc failures in append_data_file / append_session / append_lead_out / append_track
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		odraw_test_malloc_attempts_before_fail = test_number;

		result = libodraw_handle_append_data_file(
		          handle,
		          "fail.bin",
		          8,
		          LIBODRAW_FILE_TYPE_BINARY_LITTLE_ENDIAN,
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
#if defined( HAVE_WIDE_CHARACTER_TYPE )
		odraw_test_malloc_attempts_before_fail = test_number;

		result = libodraw_handle_append_data_file_wide(
		          handle,
		          L"fail.bin",
		          8,
		          LIBODRAW_FILE_TYPE_BINARY_LITTLE_ENDIAN,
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
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		odraw_test_malloc_attempts_before_fail = test_number;

		result = libodraw_handle_append_session(
		          handle,
		          20,
		          1,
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
		odraw_test_malloc_attempts_before_fail = test_number;

		result = libodraw_handle_append_lead_out(
		          handle,
		          20,
		          1,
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
		odraw_test_malloc_attempts_before_fail = test_number;

		result = libodraw_handle_append_track(
		          handle,
		          20,
		          1,
		          LIBODRAW_TRACK_TYPE_MODE1_2048,
		          0,
		          0,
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
	}
	/* Test malloc failures during 2352-byte sector reads in run-out, lead-out, unspecified, track
	 */
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		if( test_number == 0 )
		{
			offset = 9 * 2048;
		}
		else if( test_number == 1 )
		{
			offset = 11 * 2048;
		}
		else if( test_number == 2 )
		{
			offset = 12 * 2048;
		}
		else
		{
			offset = 15 * 2048;
		}
		offset = libodraw_handle_seek_offset(
		          handle,
		          offset,
		          SEEK_SET,
		          &error );

		ODRAW_TEST_ASSERT_NOT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) -1 );

		odraw_test_malloc_attempts_before_fail = 0;

		read_count = libodraw_handle_read_buffer(
		              handle,
		              read_buffer,
		              64,
		              &error );

		if( odraw_test_malloc_attempts_before_fail != -1 )
		{
			odraw_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			ODRAW_TEST_ASSERT_EQUAL_SSIZE(
			 "read_count",
			 read_count,
			 (ssize_t) -1 );

			ODRAW_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_ODRAW_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libodraw_handle_close(
	          handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libodraw_handle_free(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = odraw_test_close_file_io_handle(
	          &toc_file_io_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 file1_data );

	memory_free(
	 file0_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( data_file1_io_handle != NULL )
	{
		libbfio_handle_free(
		 &data_file1_io_handle,
		 NULL );
	}
	if( data_file0_io_handle != NULL )
	{
		libbfio_handle_free(
		 &data_file0_io_handle,
		 NULL );
	}
	if( toc_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &toc_file_io_handle,
		 NULL );
	}
	if( file1_data != NULL )
	{
		memory_free(
		 file1_data );
	}
	if( file0_data != NULL )
	{
		memory_free(
		 file0_data );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT ) */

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
	libcerror_error_t *error   = NULL;
	libodraw_handle_t *handle  = NULL;
	system_character_t *source = NULL;
	system_integer_t option    = 0;
	int result                 = 0;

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
#if defined( HAVE_DEBUG_OUTPUT ) && defined( ODRAW_TEST_HANDLE_VERBOSE )
	libodraw_notify_set_verbose(
	 1 );
	libodraw_notify_set_stream(
	 stderr,
	 NULL );
#endif

	ODRAW_TEST_RUN(
	 "libodraw_handle_initialize",
	 odraw_test_handle_initialize );

	ODRAW_TEST_RUN(
	 "libodraw_handle_free",
	 odraw_test_handle_free );

	ODRAW_TEST_RUN(
	 "libodraw_handle_get_media_size",
	 odraw_test_handle_get_media_size );

	ODRAW_TEST_RUN(
	 "libodraw_handle_get_bytes_per_sector",
	 odraw_test_handle_get_bytes_per_sector );

	ODRAW_TEST_RUN(
	 "libodraw_handle_set_bytes_per_sector",
	 odraw_test_handle_set_bytes_per_sector );

	ODRAW_TEST_RUN(
	 "libodraw_handle_get_number_of_sectors",
	 odraw_test_handle_get_number_of_sectors );

	ODRAW_TEST_RUN(
	 "libodraw_handle_get_number_of_sessions",
	 odraw_test_handle_get_number_of_sessions );

	ODRAW_TEST_RUN(
	 "libodraw_handle_append_session",
	 odraw_test_handle_append_session );

	ODRAW_TEST_RUN(
	 "libodraw_handle_get_session",
	 odraw_test_handle_get_session );

	ODRAW_TEST_RUN(
	 "libodraw_handle_get_number_of_lead_outs",
	 odraw_test_handle_get_number_of_lead_outs );

	ODRAW_TEST_RUN(
	 "libodraw_handle_append_lead_out",
	 odraw_test_handle_append_lead_out );

	ODRAW_TEST_RUN(
	 "libodraw_handle_get_lead_out",
	 odraw_test_handle_get_lead_out );

	ODRAW_TEST_RUN(
	 "libodraw_handle_get_number_of_tracks",
	 odraw_test_handle_get_number_of_tracks );

	ODRAW_TEST_RUN(
	 "libodraw_handle_append_track",
	 odraw_test_handle_append_track );

	ODRAW_TEST_RUN(
	 "libodraw_handle_get_track",
	 odraw_test_handle_get_track );

	ODRAW_TEST_RUN(
	 "libodraw_handle_append_data_file",
	 odraw_test_handle_append_data_file );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	ODRAW_TEST_RUN(
	 "libodraw_handle_append_data_file_wide",
	 odraw_test_handle_append_data_file_wide );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	ODRAW_TEST_RUN(
	 "libodraw_handle_get_data_file",
	 odraw_test_handle_get_data_file );

	ODRAW_TEST_RUN(
	 "libodraw_handle_set_maximum_number_of_open_handles",
	 odraw_test_handle_set_maximum_number_of_open_handles );

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )

	ODRAW_TEST_RUN(
	 "libodraw_handle_read_synthetic_ranges",
	 odraw_test_handle_read_synthetic_ranges );

#endif /* defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_open",
		 odraw_test_handle_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_open_wide",
		 odraw_test_handle_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_open_file_io_handle",
		 odraw_test_handle_open_file_io_handle,
		 source );

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_open_handle_io_handle",
		 odraw_test_handle_open_handle_io_handle,
		 source );

#endif /* defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT ) */

		ODRAW_TEST_RUN(
		 "libodraw_handle_close",
		 odraw_test_handle_close );

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_open_close",
		 odraw_test_handle_open_close,
		 source );

		/* Initialize test
		 */
		result = odraw_test_handle_open_source(
		          &handle,
		          source,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ODRAW_TEST_ASSERT_IS_NOT_NULL(
		 "handle",
		 handle );

		ODRAW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_signal_abort",
		 odraw_test_handle_signal_abort,
		 handle );

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_open_data_files",
		 odraw_test_handle_open_data_files,
		 source );

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_open_data_files_file_io_pool",
		 odraw_test_handle_open_data_files_file_io_pool,
		 source );

#endif /* defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_open_data_file",
		 odraw_test_handle_open_data_file,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_open_data_file_wide",
		 odraw_test_handle_open_data_file_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_open_data_file_io_handle",
		 odraw_test_handle_open_data_file_io_handle,
		 source );

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_open_read",
		 odraw_test_handle_open_read,
		 handle );

#endif /* defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT ) */

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_read_buffer",
		 odraw_test_handle_read_buffer,
		 handle );

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_read_buffer_from_run_out",
		 odraw_test_handle_read_buffer_from_run_out,
		 handle );

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_read_buffer_from_lead_out",
		 odraw_test_handle_read_buffer_from_lead_out,
		 handle );

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_read_buffer_from_unspecified_sector",
		 odraw_test_handle_read_buffer_from_unspecified_sector,
		 handle );

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_read_buffer_from_track",
		 odraw_test_handle_read_buffer_from_track,
		 handle );

#endif /* defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT ) */

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_read_buffer_at_offset",
		 odraw_test_handle_read_buffer_at_offset,
		 handle );

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_seek_offset",
		 odraw_test_handle_seek_offset,
		 handle );

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_get_run_out_at_offset",
		 odraw_test_handle_get_run_out_at_offset,
		 handle );

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_get_lead_out_at_offset",
		 odraw_test_handle_get_lead_out_at_offset,
		 handle );

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_get_track_at_offset",
		 odraw_test_handle_get_track_at_offset,
		 handle );

#endif /* defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT ) */

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_get_offset",
		 odraw_test_handle_get_offset,
		 handle );

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_internal_handle_get_basename_size",
		 odraw_test_internal_handle_get_basename_size,
		 handle );

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_internal_handle_get_basename",
		 odraw_test_internal_handle_get_basename,
		 handle );

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_internal_handle_set_basename",
		 odraw_test_internal_handle_set_basename,
		 handle );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_internal_handle_get_basename_size_wide",
		 odraw_test_internal_handle_get_basename_size_wide,
		 handle );

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_internal_handle_get_basename_wide",
		 odraw_test_internal_handle_get_basename_wide,
		 handle );

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_internal_handle_set_basename_wide",
		 odraw_test_internal_handle_set_basename_wide,
		 handle );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

#endif /* defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_set_media_values",
		 odraw_test_handle_set_media_values,
		 handle );

#endif /* defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT ) */

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_get_ascii_codepage",
		 odraw_test_handle_get_ascii_codepage,
		 handle );

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_set_ascii_codepage",
		 odraw_test_handle_set_ascii_codepage,
		 handle );

		ODRAW_TEST_RUN_WITH_ARGS(
		 "libodraw_handle_get_number_of_data_files",
		 odraw_test_handle_get_number_of_data_files,
		 handle );

		/* Clean up
		 */
		result = odraw_test_handle_close_source(
		          &handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		ODRAW_TEST_ASSERT_IS_NULL(
		 "handle",
		 handle );

		ODRAW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		odraw_test_handle_close_source(
		 &handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

