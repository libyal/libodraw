/*
 * Library cue_parser functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "odraw_test_libcerror.h"
#include "odraw_test_libodraw.h"
#include "odraw_test_macros.h"
#include "odraw_test_memory.h"
#include "odraw_test_unused.h"

#include "../libodraw/libodraw_cue_parser.h"

extern \
int libodraw_cue_scanner_suppress_error;

extern \
int libodraw_cue_parser_parse_buffer(
     libodraw_handle_t *handle,
     const uint8_t *buffer,
     size_t buffer_size,
     libcerror_error_t **error );

extern \
int libodraw_cue_parser_parse_number(
     const char *token,
     size_t token_size,
     int *number,
     libcerror_error_t **error );

extern \
int libodraw_cue_parser_parse_msf(
     const char *token,
     size_t token_size,
     uint64_t *lba,
     libcerror_error_t **error );

extern \
int libodraw_cue_parser_parse_track_type(
     const char *token,
     size_t token_size,
     uint8_t *track_type,
     libcerror_error_t **error );

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )

static const char *odraw_test_cue_full =
	"\xef\xbb\xbf"
	"CATALOG 1234567890123\n"
	"CD_ROM_XA\n"
	"; semicolon comment\n"
	"// slash comment\n"
	"CDTEXTFILE \"cdtext.cdt\"\n"
	"REM ORIGINAL MEDIA-TYPE: CD\n"
	"REM COMMENT LINE IGNORED\n"
	"REM \n"
	"REM CRLF | COMMENT\r\n"
	"ARRANGER \"Arranger\"\n"
	"COMPOSER \"Composer\"\n"
	"DISC_ID \"12345678\"\n"
	"GENRE \"Rock\"\n"
	"MESSAGE \"Message\"\n"
	"PERFORMER \"Performer\"\n"
	"SIZE_INFO \"SizeInfo\"\n"
	"SONGWRITER \"Songwriter\"\n"
	"TITLE 'SingleQuotedTitle'\n"
	"TOC_INFO1 \"Toc1\"\n"
	"TOC_INFO2 \"Toc2\"\n"
	"UPC_EAN \"UpcEan\"\n"
	"REM SESSION 01\n"
	"FILE \"track01.bin\" BINARY\n"
	"  TRACK 01 MODE1/2352\n"
	"    FLAGS DCP 4CH PRE SCMS\n"
	"    ISRC ABCDE1234567\n"
	"    PREGAP 00:02:00\n"
	"    INDEX 00 00:00:00\n"
	"    INDEX 01 00:02:00\n"
	"    POSTGAP 00:02:00\n"
	"    COPY\n"
	"    NO COPY\n"
	"    PRE_EMPHASIS\n"
	"    NO PRE_EMPHASIS\n"
	"    FOUR_CHANNEL_AUDIO\n"
	"    TWO_CHANNEL_AUDIO\n"
	"REM RUN-OUT 00:04:00\n"
	"REM LEAD-OUT 00:05:00\n"
	"REM SESSION 02\n"
	"FILE \"track02.mot\" MOTOROLA\n"
	"  TRACK 02 AUDIO\n"
	"    INDEX 01 00:06:00\n"
	"FILE \"track03.aif\" AIFF\n"
	"  TRACK 03 MODE2/2352\n"
	"    INDEX 01 00:08:00\n"
	"FILE \"track04.wav\" WAVE\n"
	"  TRACK 04 MODE2/2336\n"
	"    INDEX 01 00:10:00\n"
	"FILE \"track05.mp3\" MP3\n"
	"  TRACK 05 MODE1/2048\n"
	"    INDEX 01 00:12:00\n"
	"FILE unquoted.bin UNKNOWN\n"
	"  TRACK 06 MODE2/2048\n"
	"    INDEX 01 00:14:00\n";

static const char *odraw_test_cue_cd_da =
	"CD_DA\n"
	"TRACK AUDIO\n"
	"DATAFILE \"audio.bin\" 00:05:00\n";

static const char *odraw_test_cue_cd_rom =
	"CD_ROM\n"
	"FILE \"data.bin\" BINARY\n"
	"TRACK 01 MODE1/2048\n"
	"INDEX 01 00:00:00\n";

static const char *odraw_test_cue_file_first =
	"FILE \"image.bin\" BINARY\n"
	"TRACK 01 MODE1/2352\n"
	"INDEX 01 00:00:00\n"
	"TRACK 02 AUDIO\n"
	"INDEX 00 00:02:00\n"
	"INDEX 01 00:02:10\n"
	"REM LEAD-OUT 00:05:00\n";

static const char *odraw_test_cue_error_cases[ 11 ] = {
	"FILE \"\" BINARY\n",
	"FILE \"a.bin\" BINARY\nTRACK 02 MODE1/2048\nINDEX 01 00:00:00\n",
	"FILE \"a.bin\" BINARY\nTRACK 01 MODE1/2048\nINDEX 02 00:00:00\n",
	"REM SESSION 02\nFILE \"a.bin\" BINARY\nTRACK 01 MODE1/2048\nINDEX 01 00:00:00\n",
	"FILE \"a.bin\" BINARY\nTRACK 01 MODE1/2048\nINDEX 01 00:00:00\nTRACK 02 MODE1/2048\nINDEX 01 00:05:00\nTRACK 03 MODE1/2048\nINDEX 01 00:02:00\n",
	"REM SESSION 01\nFILE \"a.bin\" BINARY\nTRACK 01 MODE1/2048\nINDEX 01 00:05:00\nREM SESSION 02\nTRACK 02 MODE1/2048\nINDEX 01 00:06:00\nTRACK 03 MODE1/2048\nINDEX 01 00:04:00\n",
	"FILE \"a.bin\" BINARY\nTRACK 01 MODE1/2048\nINDEX 01 00:00:00\nTRACK 02 MODE1/2048\nINDEX 01 00:05:00\nREM LEAD-OUT 00:02:00\n",
	"FILE \"a.bin\" BINARY\nTRACK 01 MODE1/2048\nINDEX 01 00:00:00\nTRACK 02 MODE1/2048\nINDEX 01 00:05:00\nREM RUN-OUT 00:02:00\n",
	"CD_DA\nTRACK AUDIO\nDATAFILE \"\" 00:05:00\n",
	"CD_DA\nTRACK 01 AUDIO\nINDEX 01 00:00:00\nTRACK AUDIO\n",
	"INVALID_SYNTAX @@@\n"
};

/* Tests the libodraw_cue_parser_parse_buffer function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_cue_parser_parse_buffer(
     void )
{
	libcerror_error_t *error  = NULL;
	libodraw_handle_t *handle = NULL;
	uint8_t *buffer           = NULL;
	void *memcpy_result       = NULL;
	size_t buffer_size        = 0;
	size_t string_length      = 0;
	int case_index            = 0;
	int result                = 0;

	/* Test regular case: full CUE sheet with all directives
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

	string_length = narrow_string_length(
	                 odraw_test_cue_full );
	buffer_size   = string_length + 2;

	buffer = (uint8_t *) memory_allocate(
	                      sizeof( uint8_t ) * buffer_size );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "buffer",
	 buffer );

	memcpy_result = memory_copy(
	                 buffer,
	                 odraw_test_cue_full,
	                 string_length );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	buffer[ string_length ]     = 0;
	buffer[ string_length + 1 ] = 0;

	result = libodraw_cue_parser_parse_buffer(
	          handle,
	          buffer,
	          buffer_size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 buffer );

	buffer = NULL;

	result = libodraw_handle_free(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test CD_DA with DATAFILE
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	string_length = narrow_string_length(
	                 odraw_test_cue_cd_da );
	buffer_size   = string_length + 2;

	buffer = (uint8_t *) memory_allocate(
	                      sizeof( uint8_t ) * buffer_size );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "buffer",
	 buffer );

	memcpy_result = memory_copy(
	                 buffer,
	                 odraw_test_cue_cd_da,
	                 string_length );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	buffer[ string_length ]     = 0;
	buffer[ string_length + 1 ] = 0;

	result = libodraw_cue_parser_parse_buffer(
	          handle,
	          buffer,
	          buffer_size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 buffer );

	buffer = NULL;

	result = libodraw_handle_free(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test CD_ROM session type
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	string_length = narrow_string_length(
	                 odraw_test_cue_cd_rom );
	buffer_size   = string_length + 2;

	buffer = (uint8_t *) memory_allocate(
	                      sizeof( uint8_t ) * buffer_size );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "buffer",
	 buffer );

	memcpy_result = memory_copy(
	                 buffer,
	                 odraw_test_cue_cd_rom,
	                 string_length );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	buffer[ string_length ]     = 0;
	buffer[ string_length + 1 ] = 0;

	result = libodraw_cue_parser_parse_buffer(
	          handle,
	          buffer,
	          buffer_size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 buffer );

	buffer = NULL;

	result = libodraw_handle_free(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test FILE-first grammar branch with trailing lead-out
	 */
	result = libodraw_handle_initialize(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	string_length = narrow_string_length(
	                 odraw_test_cue_file_first );
	buffer_size   = string_length + 2;

	buffer = (uint8_t *) memory_allocate(
	                      sizeof( uint8_t ) * buffer_size );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "buffer",
	 buffer );

	memcpy_result = memory_copy(
	                 buffer,
	                 odraw_test_cue_file_first,
	                 string_length );

	ODRAW_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	buffer[ string_length ]     = 0;
	buffer[ string_length + 1 ] = 0;

	result = libodraw_cue_parser_parse_buffer(
	          handle,
	          buffer,
	          buffer_size,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 buffer );

	buffer = NULL;

	result = libodraw_handle_free(
	          &handle,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libodraw_cue_parser_parse_buffer(
	          NULL,
	          NULL,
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

	for( case_index = 0;
	     case_index < 11;
	     case_index++ )
	{
		result = libodraw_handle_initialize(
		          &handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		string_length = narrow_string_length(
		                 odraw_test_cue_error_cases[ case_index ] );
		buffer_size   = string_length + 2;

		buffer = (uint8_t *) memory_allocate(
		                      sizeof( uint8_t ) * buffer_size );

		ODRAW_TEST_ASSERT_IS_NOT_NULL(
		 "buffer",
		 buffer );

		memcpy_result = memory_copy(
		                 buffer,
		                 odraw_test_cue_error_cases[ case_index ],
		                 string_length );

		ODRAW_TEST_ASSERT_IS_NOT_NULL(
		 "memcpy_result",
		 memcpy_result );

		buffer[ string_length ]     = 0;
		buffer[ string_length + 1 ] = 0;

		libodraw_cue_scanner_suppress_error = 1;

		result = libodraw_cue_parser_parse_buffer(
		          handle,
		          buffer,
		          buffer_size,
		          &error );

		libodraw_cue_scanner_suppress_error = 0;

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}

		memory_free(
		 buffer );

		buffer = NULL;

		result = libodraw_handle_free(
		          &handle,
		          &error );

		ODRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	return( 1 );

on_error:
	if( buffer != NULL )
	{
		memory_free(
		 buffer );
	}
	if( handle != NULL )
	{
		libodraw_handle_free(
		 &handle,
		 NULL );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libodraw_cue_parser_parse_number function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_cue_parser_parse_number(
      void )
{
	libcerror_error_t *error = NULL;
	int number               = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libodraw_cue_parser_parse_number(
	          "0",
	          1,
	          &number,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number",
	 number,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_number(
	          "9",
	          1,
	          &number,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number",
	 number,
	 9 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_number(
	          "00",
	          2,
	          &number,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number",
	 number,
	 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_number(
	          "42",
	          2,
	          &number,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number",
	 number,
	 42 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_number(
	          "99",
	          2,
	          &number,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "number",
	 number,
	 99 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_cue_parser_parse_number(
	          NULL,
	          1,
	          &number,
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

	result = libodraw_cue_parser_parse_number(
	          "1",
	          0,
	          &number,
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

	result = libodraw_cue_parser_parse_number(
	          "12",
	          3,
	          &number,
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

	result = libodraw_cue_parser_parse_number(
	          "A",
	          1,
	          &number,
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

	result = libodraw_cue_parser_parse_number(
	          "1A",
	          2,
	          &number,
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

	result = libodraw_cue_parser_parse_number(
	          "1",
	          1,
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

/* Tests the libodraw_cue_parser_parse_msf function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_cue_parser_parse_msf(
      void )
{
	libcerror_error_t *error = NULL;
	uint64_t lba             = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libodraw_cue_parser_parse_msf(
	          "00:00:00",
	          8,
	          &lba,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT64(
	 "lba",
	 lba,
	 (uint64_t) 0 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_msf(
	          "00:00:02",
	          8,
	          &lba,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT64(
	 "lba",
	 lba,
	 (uint64_t) 2 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_msf(
	          "00:01:00",
	          8,
	          &lba,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT64(
	 "lba",
	 lba,
	 (uint64_t) 75 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_msf(
	          "01:00:00",
	          8,
	          &lba,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT64(
	 "lba",
	 lba,
	 (uint64_t) 4500 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_msf(
	          "02:04:02",
	          8,
	          &lba,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT64(
	 "lba",
	 lba,
	 ( (uint64_t) 2 * 60 * 75 ) + ( (uint64_t) 4 * 75 ) + (uint64_t) 2 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_cue_parser_parse_msf(
	          NULL,
	          8,
	          &lba,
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

	result = libodraw_cue_parser_parse_msf(
	          "",
	          0,
	          &lba,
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

	result = libodraw_cue_parser_parse_msf(
	          "00:00:0",
	          7,
	          &lba,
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

	result = libodraw_cue_parser_parse_msf(
	          "00:00:000",
	          9,
	          &lba,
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

	result = libodraw_cue_parser_parse_msf(
	          "00-00-00",
	          8,
	          &lba,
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

	result = libodraw_cue_parser_parse_msf(
	          "A0:00:00",
	          8,
	          &lba,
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

	result = libodraw_cue_parser_parse_msf(
	          "00:0O:00",
	          8,
	          &lba,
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

	result = libodraw_cue_parser_parse_msf(
	          "00:00:0A",
	          8,
	          &lba,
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

	result = libodraw_cue_parser_parse_msf(
	          "00:00:00",
	          8,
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

/* Tests the libodraw_cue_parser_parse_track_type function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_cue_parser_parse_track_type(
      void )
{
	libcerror_error_t *error   = NULL;
	uint8_t track_type         = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libodraw_cue_parser_parse_track_type(
	          "CDG",
	          3,
	          &track_type,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT8(
	 "track_type",
	 track_type,
	 LIBODRAW_TRACK_TYPE_CDG );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_track_type(
	          "AUDIO",
	          5,
	          &track_type,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT8(
	 "track_type",
	 track_type,
	 LIBODRAW_TRACK_TYPE_AUDIO );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_track_type(
	          "CDI/2336",
	          8,
	          &track_type,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT8(
	 "track_type",
	 track_type,
	 LIBODRAW_TRACK_TYPE_CDI_2336 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_track_type(
	          "CDI/2352",
	          8,
	          &track_type,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT8(
	 "track_type",
	 track_type,
	 LIBODRAW_TRACK_TYPE_CDI_2352 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_track_type(
	          "MODE1_RAW",
	          9,
	          &track_type,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT8(
	 "track_type",
	 track_type,
	 LIBODRAW_TRACK_TYPE_MODE1_2352 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_track_type(
	          "MODE2_RAW",
	          9,
	          &track_type,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT8(
	 "track_type",
	 track_type,
	 LIBODRAW_TRACK_TYPE_MODE2_2352 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_track_type(
	          "MODE1/2048",
	          10,
	          &track_type,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT8(
	 "track_type",
	 track_type,
	 LIBODRAW_TRACK_TYPE_MODE1_2048 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_track_type(
	          "MODE1/2352",
	          10,
	          &track_type,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT8(
	 "track_type",
	 track_type,
	 LIBODRAW_TRACK_TYPE_MODE1_2352 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_track_type(
	          "MODE2/2048",
	          10,
	          &track_type,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT8(
	 "track_type",
	 track_type,
	 LIBODRAW_TRACK_TYPE_MODE2_2048 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_track_type(
	          "MODE2/2324",
	          10,
	          &track_type,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT8(
	 "track_type",
	 track_type,
	 LIBODRAW_TRACK_TYPE_MODE2_2324 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_track_type(
	          "MODE2/2336",
	          10,
	          &track_type,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT8(
	 "track_type",
	 track_type,
	 LIBODRAW_TRACK_TYPE_MODE2_2336 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_track_type(
	          "MODE2/2352",
	          10,
	          &track_type,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT8(
	 "track_type",
	 track_type,
	 LIBODRAW_TRACK_TYPE_MODE2_2352 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test that unsupported track types result in
	 * LIBODRAW_TRACK_TYPE_UNKNOWN
	 */
	result = libodraw_cue_parser_parse_track_type(
	          "FOO",
	          3,
	          &track_type,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT8(
	 "track_type",
	 track_type,
	 LIBODRAW_TRACK_TYPE_UNKNOWN );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_track_type(
	          "CDI/1234",
	          8,
	          &track_type,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT8(
	 "track_type",
	 track_type,
	 LIBODRAW_TRACK_TYPE_UNKNOWN );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_track_type(
	          "MODE3/2048",
	          10,
	          &track_type,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT8(
	 "track_type",
	 track_type,
	 LIBODRAW_TRACK_TYPE_UNKNOWN );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libodraw_cue_parser_parse_track_type(
	          "MODE1/9999",
	          10,
	          &track_type,
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_EQUAL_UINT8(
	 "track_type",
	 track_type,
	 LIBODRAW_TRACK_TYPE_UNKNOWN );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libodraw_cue_parser_parse_track_type(
	          NULL,
	          3,
	          &track_type,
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

	result = libodraw_cue_parser_parse_track_type(
	          "CDG",
	          0,
	          &track_type,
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

	result = libodraw_cue_parser_parse_track_type(
	          "CDG",
	          3,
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

#endif /* defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )

	ODRAW_TEST_RUN(
	 "libodraw_cue_parser_parse_number",
	 odraw_test_cue_parser_parse_number );

	ODRAW_TEST_RUN(
	 "libodraw_cue_parser_parse_msf",
	 odraw_test_cue_parser_parse_msf );

	ODRAW_TEST_RUN(
	 "libodraw_cue_parser_parse_track_type",
	 odraw_test_cue_parser_parse_track_type );

	ODRAW_TEST_RUN(
	 "libodraw_cue_parser_parse_buffer",
	 odraw_test_cue_parser_parse_buffer );

#endif /* defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBODRAW_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

