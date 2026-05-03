/*==============================================================================
 Copyright (c) 2014-2026, Isaac Marino Bavaresco
 All rights reserved.

 Redistribution and use in source and binary forms, with or without
 modification, are permitted provided that the following conditions are met:
     * Redistributions of source code must retain the above copyright
       notice, this list of conditions and the following disclaimer.
     * Neither the name of the author nor the
       names of its contributors may be used to endorse or promote products
       derived from this software without specific prior written permission.;;

 THIS SOFTWARE IS PROVIDED BY THE AUTHOR ''AS IS'' AND ANY
 EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 DISCLAIMED. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY
 DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
==============================================================================*/
#include <string.h>
/*
#include <ctype.h>
#include <stdint.h>
#include <string.h>
*/
#include "GapBuffer.h"
/*============================================================================*/
#define	FILL_CHARACTER	'*'
/*============================================================================*/
int GapBufferInit( gapbuffer_t *p, char *Buffer, ssize_t BufferSize )
	{
	if( p == NULL || Buffer == NULL || BufferSize <= 0 )
		return -1;

	p->Buffer			= Buffer;
	p->BufferSize		= (size_t)BufferSize;
	p->TextLength		= 0;
	p->InsertPosition	= 0;

#if			defined FILL_CHARACTER
	memset( p->Buffer, FILL_CHARACTER, p->BufferSize );
#endif	/*	defined FILL_CHARACTER */

	return 1;
	}
/*============================================================================*/
int GapBufferGetChar( const gapbuffer_t *p, ssize_t Position )
	{
	if( p == NULL || Position < 0 || Position > p->TextLength )
		return -1;

	if( Position == p->TextLength )
		return 0;

	if( Position < p->InsertPosition )
		return p->Buffer[Position];
	else
		return p->Buffer[p->BufferSize - p->TextLength + Position];
	}
/*============================================================================*/
int GapBufferGetCharUnderCursor( const gapbuffer_t *p )
	{
	if( p == NULL || p->InsertPosition > p->TextLength )
		return -1;

	if( p->InsertPosition == p->TextLength )
		return 0;

	return p->Buffer[p->BufferSize - p->TextLength + p->InsertPosition];
	}
/*============================================================================*/
int GapBufferInsertChar( gapbuffer_t *p, char c )
	{
	if( p == NULL )
		return -1;

	if( c == '\0' )
		return 0;

	if( p->TextLength >= p->BufferSize )
		return -1;

	if( p->InsertPosition > p->TextLength || p->InsertPosition >= p->BufferSize )
		return -2;

	p->Buffer[p->InsertPosition]	= c;
	p->InsertPosition++;
	p->TextLength++;

	return 1;
	}
/*============================================================================*/
int GapBufferInsertStr( gapbuffer_t *p, const char *s )
	{
	int Length;

	if( p == NULL || s == NULL )
		return -1;

	Length	= strlen( s );

	if( Length == 0 )
		return 0;

	if( Length > p->BufferSize - p->TextLength )
		return -2;

	if( p->InsertPosition > p->TextLength || p->InsertPosition >= p->BufferSize )
		return -3;

	strcpy( &p->Buffer[p->InsertPosition], s );
	p->InsertPosition	+= Length;
	p->TextLength		+= Length;

	return 1;
	}
/*============================================================================*/
int GapBufferDeleteBack( gapbuffer_t *p )
	{
	int	c;

	if( p == NULL )
		return -1;

	if( p->TextLength == 0 || p->InsertPosition == 0 )
		return 0;

	if( p->InsertPosition > p->TextLength || p->InsertPosition > p->BufferSize )
		return -2;

	p->TextLength--;
	p->InsertPosition--;
	c	= (int)p->Buffer[p->InsertPosition];
#if			defined FILL_CHARACTER
	p->Buffer[p->InsertPosition]	= FILL_CHARACTER;
#endif	/*	defined FILL_CHARACTER */

	return c;
	}
/*============================================================================*/
int GapBufferDeleteFwd( gapbuffer_t *p )
	{
	int	c;

	if( p == NULL || p->InsertPosition > p->TextLength )
		return -1;

	if( p->TextLength == 0 || p->InsertPosition == p->TextLength )
		return 0;

	if( p->InsertPosition > p->TextLength || p->InsertPosition > p->BufferSize )
		return -2;

	c	= (int)p->Buffer[p->BufferSize-p->TextLength+p->InsertPosition];
#if			defined FILL_CHARACTER
	p->Buffer[p->BufferSize-p->TextLength+p->InsertPosition]	= FILL_CHARACTER;
#endif	/*	defined FILL_CHARACTER */
	p->TextLength--;

	return c;
	}
/*============================================================================*/
ssize_t GapBufferGetInsertionPoint( const gapbuffer_t *p )
	{
	if( p == NULL )
		return -1;

	return p->InsertPosition;
	}
/*============================================================================*/
ssize_t GapBufferGetTextLength( const gapbuffer_t *p )
	{
	if( p == NULL )
		return -1;

	return p->TextLength;
	}
/*============================================================================*/
ssize_t GapBufferGetBufferSize( const gapbuffer_t *p )
	{
	if( p == NULL )
		return -1;

	return p->BufferSize;
	}
/*============================================================================*/
int GapBufferSetInsertionPoint( gapbuffer_t *p, ssize_t NewPosition )
	{
	if( p == NULL )
		return -1;

	if( NewPosition < 0 || NewPosition > p->TextLength )
		return -2;

	if( NewPosition == p->InsertPosition )
		return 0;

	if( p->TextLength < p->BufferSize )
		{
		if( NewPosition < p->InsertPosition )
			{
			memmove( &p->Buffer[p->BufferSize - p->TextLength + NewPosition], &p->Buffer[NewPosition], p->InsertPosition - NewPosition );
#if			defined FILL_CHARACTER
			memset( &p->Buffer[NewPosition], FILL_CHARACTER, p->InsertPosition - NewPosition );
#endif	/*	defined FILL_CHARACTER */
			}
		else
			{
			memmove( &p->Buffer[p->InsertPosition], &p->Buffer[p->BufferSize - p->TextLength + p->InsertPosition], NewPosition - p->InsertPosition );
#if			defined FILL_CHARACTER
			memset( &p->Buffer[p->BufferSize - p->TextLength + p->InsertPosition], FILL_CHARACTER, NewPosition - p->InsertPosition );
#endif	/*	defined FILL_CHARACTER */
			}
		}

	p->InsertPosition	= NewPosition;

	return 1;
	}
/*============================================================================*/
int GapBufferMoveInsertionPoint( gapbuffer_t *p, ssize_t Offset )
	{
	if( p == NULL )
		return -1;

	if( Offset == 0 )
		return 0;

	if( Offset < 0 )
		{
		Offset	= -Offset;
		if( Offset > p->InsertPosition )
			return -2;
		p->InsertPosition	-= Offset;
		if( p->TextLength < p->BufferSize )
			{
			memmove( &p->Buffer[p->InsertPosition + p->BufferSize - p->TextLength], &p->Buffer[p->InsertPosition], Offset );
#if			defined FILL_CHARACTER
			memset( &p->Buffer[p->InsertPosition], FILL_CHARACTER, Offset );
#endif	/*	defined FILL_CHARACTER */
			}
		}
	else
		{
		if( Offset > p->TextLength - p->InsertPosition )
			return -2;
		if( p->TextLength < p->BufferSize )
			{
			memmove( &p->Buffer[p->InsertPosition], &p->Buffer[p->InsertPosition + p->BufferSize - p->TextLength], Offset );
#if			defined FILL_CHARACTER
			memset( &p->Buffer[p->InsertPosition + p->BufferSize - p->TextLength], FILL_CHARACTER, Offset );
#endif	/*	defined FILL_CHARACTER */
			}
		p->InsertPosition	+= Offset;
		}

	return 1;
	}
/*============================================================================*/
