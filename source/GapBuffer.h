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
#if			!defined __GAPBUFFER_H_
#define __GAPBUFFER_H_
/*============================================================================*/
#include <string.h>
/*============================================================================*/
typedef struct
	{
	char	*Buffer;
	size_t	BufferSize;
	size_t	TextLength;
	size_t	InsertPosition;
	} gapbuffer_t;
/*============================================================================*/
int 	GapBufferInit				( 		gapbuffer_t *p, char *Buffer, ssize_t BufferSize );
int 	GapBufferGetChar			( const gapbuffer_t *p, ssize_t Position );
int 	GapBufferGetCharUnderCursor	( const gapbuffer_t *p );
int 	GapBufferInsertChar			( 		gapbuffer_t *p, char c );
int 	GapBufferInsertStr			( 		gapbuffer_t *p, const char *s );
int 	GapBufferDeleteBack			( 		gapbuffer_t *p );
int		GapBufferDeleteFwd			( 		gapbuffer_t *p );
ssize_t GapBufferGetInsertionPoint	( const gapbuffer_t *p );
ssize_t	GapBufferGetTextLength		( const gapbuffer_t *p );
ssize_t	GapBufferGetBufferSize		( const gapbuffer_t *p );
int		GapBufferSetInsertionPoint	(		gapbuffer_t *p, ssize_t NewPosition );
int		GapBufferMoveInsertionPoint	(		gapbuffer_t *p, ssize_t Offset );
/*============================================================================*/
#endif	/*	!defined __GAPBUFFER_H_ */
/*============================================================================*/
