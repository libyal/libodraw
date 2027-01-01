/*
 * Tools signal functions test program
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

#include "odraw_test_function_hooks.h"
#include "odraw_test_libcerror.h"
#include "odraw_test_macros.h"
#include "odraw_test_unused.h"

#include "../odrawtools/odrawtools_signal.h"

void odraw_test_tools_signal_handler_function(
      odrawtools_signal_t signal ODRAW_TEST_ATTRIBUTE_UNUSED )
{
	ODRAW_TEST_UNREFERENCED_PARAMETER( signal )
}

#if defined( WINAPI )

/* Tests the odrawtools_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_signal_handler(
     void )
{
	BOOL result = 0;

	/* Test regular cases
	 */
	result = odrawtools_signal_handler(
	          CTRL_C_EVENT );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) TRUE );

	result = odrawtools_signal_handler(
	          CTRL_LOGOFF_EVENT );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) FALSE );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( WINAPI ) */

/* Tests the odrawtools_signal_attach function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_signal_attach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = odrawtools_signal_attach(
	          odraw_test_tools_signal_handler_function,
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
	result = odrawtools_signal_attach(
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

#if !defined( WINAPI ) && defined( ODRAW_TEST_FUNCTION_HOOKS )
	/* Test error cases with the signal function failing
	 */
	odraw_test_signal_attempts_before_fail = 0;

	result = odrawtools_signal_attach(
	          odraw_test_tools_signal_handler_function,
	          &error );

	if( odraw_test_signal_attempts_before_fail != -1 )
	{
		odraw_test_signal_attempts_before_fail = -1;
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
#endif /* !defined( WINAPI ) && defined( ODRAW_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the odrawtools_signal_detach function
 * Returns 1 if successful or 0 if not
 */
int odraw_test_tools_signal_detach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = odrawtools_signal_detach(
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !defined( WINAPI ) && defined( ODRAW_TEST_FUNCTION_HOOKS )
	/* Test error cases with the signal function failing
	 */
	odraw_test_signal_attempts_before_fail = 0;

	result = odrawtools_signal_detach(
	          &error );

	if( odraw_test_signal_attempts_before_fail != -1 )
	{
		odraw_test_signal_attempts_before_fail = -1;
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
	/* Restore the default signal handler
	 */
	result = odrawtools_signal_detach(
	          &error );

	ODRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ODRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* !defined( WINAPI ) && defined( ODRAW_TEST_FUNCTION_HOOKS ) */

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

#if defined( WINAPI )

	ODRAW_TEST_RUN(
	 "odrawtools_signal_handler",
	 odraw_test_tools_signal_handler );

#endif /* defined( WINAPI ) */

	ODRAW_TEST_RUN(
	 "odrawtools_signal_attach",
	 odraw_test_tools_signal_attach );

	ODRAW_TEST_RUN(
	 "odrawtools_signal_detach",
	 odraw_test_tools_signal_detach );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
