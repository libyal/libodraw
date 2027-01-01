/*
 * Tools info_handle type test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "odraw_test_getopt.h"
#include "odraw_test_libcerror.h"
#include "odraw_test_libodraw.h"
#include "odraw_test_macros.h"
#include "odraw_test_memory.h"
#include "odraw_test_unused.h"

#include "../odrawtools/info_handle.h"

/* Tests the info_handle_get_data_file_type and info_handle_get_track_type functions
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_info_handle_get_types(
     void )
{
	uint8_t file_types[ 7 ] = {
		LIBODRAW_FILE_TYPE_BINARY_LITTLE_ENDIAN,
		LIBODRAW_FILE_TYPE_BINARY_BIG_ENDIAN,
		LIBODRAW_FILE_TYPE_AUDIO_AIFF,
		LIBODRAW_FILE_TYPE_AUDIO_WAVE,
		LIBODRAW_FILE_TYPE_AUDIO_MPEG1_LAYER3,
		LIBODRAW_FILE_TYPE_UNKNOWN,
		0xff
	};

	uint8_t track_types[ 12 ] = {
		LIBODRAW_TRACK_TYPE_AUDIO,
		LIBODRAW_TRACK_TYPE_CDG,
		LIBODRAW_TRACK_TYPE_MODE1_2048,
		LIBODRAW_TRACK_TYPE_MODE1_2352,
		LIBODRAW_TRACK_TYPE_MODE2_2048,
		LIBODRAW_TRACK_TYPE_MODE2_2324,
		LIBODRAW_TRACK_TYPE_MODE2_2336,
		LIBODRAW_TRACK_TYPE_MODE2_2352,
		LIBODRAW_TRACK_TYPE_CDI_2336,
		LIBODRAW_TRACK_TYPE_CDI_2352,
		LIBODRAW_TRACK_TYPE_UNKNOWN,
		0xff
	};

	const char *type_string = NULL;
	int index               = 0;

	for( index = 0;
	     index < 7;
	     index++ )
	{
		type_string = info_handle_get_data_file_type(
		               file_types[ index ] );

		ODRAW_TEST_ASSERT_IS_NOT_NULL(
		 "type_string",
		 type_string );
	}
	for( index = 0;
	     index < 12;
	     index++ )
	{
		type_string = info_handle_get_track_type(
		               track_types[ index ] );

		ODRAW_TEST_ASSERT_IS_NOT_NULL(
		 "type_string",
		 type_string );
	}
	return( 1 );

on_error:
	return( 0 );
}

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_ODRAW_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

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

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( odraw_test_malloc_attempts_before_fail != -1 )
		{
			odraw_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( odraw_test_memset_attempts_before_fail != -1 )
		{
			odraw_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free, signal_abort, open_input, close, and fprint functions
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_info_handle_fprint(
     const system_character_t *source )
{
	FILE *output_stream        = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases with NULL info_handle
	 */
	result = info_handle_free(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_signal_abort(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "missing.cue" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_data_files_fprint(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_sessions_fprint(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_lead_outs_fprint(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_tracks_fprint(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_image_fprint(
	          NULL,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test synthetic data files, sessions, lead-outs, tracks printing
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	output_stream = file_stream_open(
	                 _SYSTEM_STRING( "odraw_test_tools_info_handle.log" ),
	                 FILE_STREAM_OPEN_WRITE );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	info_handle->notify_stream = output_stream;

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "nonexistent_odraw_info_test.cue" ),
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close(
	          info_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Append synthetic entries so every fprint loop executes
	 */
	result = libodraw_handle_append_data_file(
	          info_handle->input_handle,
	          "track01.bin",
	          11,
	          LIBODRAW_FILE_TYPE_BINARY_LITTLE_ENDIAN,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_append_session(
	          info_handle->input_handle,
	          0,
	          100,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_append_lead_out(
	          info_handle->input_handle,
	          100,
	          50,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libodraw_handle_append_track(
	          info_handle->input_handle,
	          0,
	          100,
	          LIBODRAW_TRACK_TYPE_MODE1_2048,
	          0,
	          0,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_image_fprint(
	          info_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_ODRAW_TEST_MEMORY )
	/* Test malloc failure in info_handle_data_files_fprint
	 */
	odraw_test_malloc_attempts_before_fail = 1;

	result = info_handle_data_files_fprint(
	          info_handle,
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

	result = info_handle_free(
	          &info_handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with real input specimen if provided (both normal and ignore_data_files)
	 */
	if( source != NULL )
	{
		result = info_handle_initialize(
		          &info_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		info_handle->notify_stream = output_stream;

		result = info_handle_open_input(
		          info_handle,
		          source,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = info_handle_image_fprint(
		          info_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = info_handle_close(
		          info_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		info_handle->ignore_data_files = 1;

		result = info_handle_open_input(
		          info_handle,
		          source,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = info_handle_close(
		          info_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = info_handle_free(
		          &info_handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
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
	 "info_handle_get_types",
	 odraw_test_tools_info_handle_get_types );

	ODRAW_TEST_RUN(
	 "info_handle_initialize",
	 odraw_test_tools_info_handle_initialize );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	ODRAW_TEST_RUN_WITH_ARGS(
	 "info_handle_fprint",
	 odraw_test_tools_info_handle_fprint,
	 source );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
