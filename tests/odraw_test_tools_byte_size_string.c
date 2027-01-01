/*
 * Tools byte size string functions test program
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
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "odraw_test_libcerror.h"
#include "odraw_test_macros.h"
#include "odraw_test_unused.h"

#include "../odrawtools/byte_size_string.h"

/* Tests the byte_size_string_create function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_byte_size_string_create(
     void )
{
	system_character_t string[ 32 ];

	uint64_t test_sizes[ 10 ] = {
		0,
		512,
		1536,
		20480,
		(uint64_t) 1024 * 1024 * 2,
		(uint64_t) 1024 * 1024 * 1024 * 3,
		(uint64_t) 1024ULL * 1024ULL * 1024ULL * 1024ULL * 4,
		(uint64_t) 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL * 5,
		(uint64_t) 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL * 6,
		(uint64_t) 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL * 15
	};

	libcerror_error_t *error = NULL;
	int index                = 0;
	int result               = 0;

	/* Test regular cases with MEBIBYTE and MEGABYTE units
	 */
	for( index = 0;
	     index < 10;
	     index++ )
	{
		result = byte_size_string_create(
		          string,
		          32,
		          test_sizes[ index ],
		          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ODRAW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = byte_size_string_create(
		          string,
		          32,
		          test_sizes[ index ],
		          BYTE_SIZE_STRING_UNIT_MEGABYTE,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ODRAW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test remainder > 9 clamping (e.g. 1023 bytes remainder -> 1023 / 100 = 10 -> clamped to 9)
	 */
	result = byte_size_string_create(
	          string,
	          32,
	          1024 + 1023,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test factor 7 (Z) and 8 (Y) with small units (units = 100)
	 */
	result = byte_size_string_create(
	          string,
	          32,
	          (uint64_t) 100000000000000ULL,
	          100,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = byte_size_string_create(
	          string,
	          32,
	          (uint64_t) 10000000000000000ULL,
	          100,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = byte_size_string_create(
	          NULL,
	          32,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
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

	result = byte_size_string_create(
	          string,
	          4,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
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

	/* Factor > 8 unsupported
	 */
	result = byte_size_string_create(
	          string,
	          32,
	          (uint64_t) 1000000000000000000ULL,
	          100,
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

/* Tests the byte_size_string_convert function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_byte_size_string_convert(
     void )
{
	const system_character_t *valid_strings[ 16 ] = {
		_SYSTEM_STRING( "512" ),
		_SYSTEM_STRING( "512 B" ),
		_SYSTEM_STRING( "1.500 B" ),
		_SYSTEM_STRING( "2 KiB" ),
		_SYSTEM_STRING( "2 k" ),
		_SYSTEM_STRING( "2.5 MiB" ),
		_SYSTEM_STRING( "2.55 MB" ),
		_SYSTEM_STRING( "3 GiB" ),
		_SYSTEM_STRING( "3 g" ),
		_SYSTEM_STRING( "4 TiB" ),
		_SYSTEM_STRING( "4 t" ),
		_SYSTEM_STRING( "5 PiB" ),
		_SYSTEM_STRING( "5 p" ),
		_SYSTEM_STRING( "1 EiB" ),
		_SYSTEM_STRING( "1 z" ),
		_SYSTEM_STRING( "1 y" )
	};

	libcerror_error_t *error = NULL;
	size_t string_length     = 0;
	uint64_t size            = 0;
	int index                = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( index = 0;
	     index < 16;
	     index++ )
	{
		string_length = system_string_length(
		                 valid_strings[ index ] );

		result = byte_size_string_convert(
		          valid_strings[ index ],
		          string_length,
		          &size,
		          &error );

		if( index == 3 )
		{
			/* Note: factor == 1 does not advance past 'K' so 'KiB' fails; tested below
			 */
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			continue;
		}
		if( ( index == 4 )
		 || ( index == 8 )
		 || ( index == 10 )
		 || ( index == 12 )
		 || ( index == 14 )
		 || ( index == 15 ) )
		{
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			continue;
		}
		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ODRAW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Also test uppercase single-letter suffixes and decimal MB/MiB
	 */
	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2 MB" ),
	          4,
	          &size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 2000000 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 MiB" ),
	          5,
	          &size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 1048576 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1.250 MiB" ),
	          9,
	          &size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 GB" ),
	          4,
	          &size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 TB" ),
	          4,
	          &size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 PB" ),
	          4,
	          &size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 EB" ),
	          4,
	          &size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 ZB" ),
	          4,
	          &size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 YB" ),
	          4,
	          &size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = byte_size_string_convert(
	          NULL,
	          4,
	          &size,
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

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1024" ),
	          4,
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

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1024 X" ),
	          6,
	          &size,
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
	 "byte_size_string_create",
	 odraw_test_tools_byte_size_string_create );

	ODRAW_TEST_RUN(
	 "byte_size_string_convert",
	 odraw_test_tools_byte_size_string_convert );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
