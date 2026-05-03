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
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <conio.h>
#include <ctype.h>
#include <stdint.h>
#include <string.h>
#include "TextEditor.h"
/*============================================================================*/
int GapEditorInit( gapeditor_t *p, char *Buffer, ssize_t BufferLength, unsigned w, unsigned h )
	{
	if( p == NULL || Buffer == NULL || BufferLength <= 0 || w == 0 || h == 0 )
		return -1;

	if( GapBufferInit( &p->Buffer, Buffer, BufferLength ) < 0 )
		return -1;

	p->ViewPortWidth	= w;
	p->ViewPortHeight	= h;
	p->ViewPortStart	= 0;

	p->CursorLine		= 0;
	p->CursorColumn		= 0;
	p->DesiredColumn	= 0;

	p->ParagraphStart	= 0;
	p->ParagraphEnd		= 0;

	p->LineStart		= 0;
	p->LineEnd			= 0;

	return 1;
	}
/*============================================================================*/
int GapEditorInsertChar( gapeditor_t *p, char c )
	{
	if( p == NULL )
		return -1;

	if( GapBufferInsertChar( &p->Buffer, c ) <= 0 )
		return -1;

	/* We are creating a new paragraph... */
	if( c == '\r' )
		{
		unsigned	n;

		p->ParagraphStart	= GapBufferGetInsertionPoint( &p->Buffer );

		/* Find the Paragraph end. */
//		for( p->ParagraphEnd = p->ParagraphStart; ( c = GapBufferGetChar( &p->Buffer, p->ParagraphEnd )) > 0 && c != '\r'; p->ParagraphEnd++ )
//			{}
		p->ParagraphEnd++;

		p->LineStart		= p->ParagraphStart;

		/* Find the line end. */
		for( p->LineEnd = p->LineStart, n = 0; p->LineEnd < p->ParagraphEnd && n < p->ViewPortWidth; p->LineEnd++, n++ )
			{}

		p->CursorLine++;
		if( p->CursorColumn >= p->ViewPortWidth )
			p->CursorLine++;

		p->CursorColumn		= 0;
		}
	else
		{
		p->ParagraphEnd++;
		if( ++p->CursorColumn >= p->ViewPortWidth )
			{
			unsigned	n;

			p->CursorColumn	   -= p->ViewPortWidth;
			p->LineStart		= GapBufferGetInsertionPoint( &p->Buffer ) - p->CursorColumn;

			/* Find the line end. */
			for( p->LineEnd = p->LineStart + p->CursorColumn, n = p->CursorColumn; p->LineEnd < p->ParagraphEnd && n < p->ViewPortWidth; p->LineEnd++, n++ )
				{}

			p->CursorLine++;
			}
		else if( p->LineEnd - p->LineStart < p->ViewPortWidth )
			p->LineEnd++;
		}

	p->DesiredColumn	= p->CursorColumn;

	while( p->CursorLine >= p->ViewPortHeight )
		{
		unsigned	n;

		p->CursorLine--;
		/* Advance the viewport start to the beginning of the next line. */
		for( n = 0; n < p->ViewPortWidth && ( c = GapBufferGetChar( &p->Buffer, p->ViewPortStart )) > 0 && c != '\r'; n++, p->ViewPortStart++ )
			{}
		if( c == '\r' )
			p->ViewPortStart++;
		}

	return 0;
	}
/*============================================================================*/
int GapEditorDeleteFwd( gapeditor_t *p )
	{
	int	c;

	if( p == NULL )
		return -1;

	if(( c = GapBufferDeleteFwd( &p->Buffer )) <= 0 )
		return -1;

	/* We just deleted an 'ENTER', that is, we are merging two consecutive paragraphs... */
	if( c == '\r' )
		{
		/* Find the new paragraph end. */
		for( p->ParagraphEnd = GapBufferGetInsertionPoint( &p->Buffer); ( c = GapBufferGetChar( &p->Buffer, p->ParagraphEnd )) > 0 && c != '\r'; p->ParagraphEnd++ )
			{}

		p->LineEnd	= p->LineStart + p->ViewPortWidth;
		}
	/* We just deleted a regular character... */
	else
		/* ...our paragraph is being shortened. */
		p->ParagraphEnd--;

	if( p->LineEnd > p->ParagraphEnd )
		p->LineEnd	= p->ParagraphEnd;

	return 1;
	}
/*============================================================================*/
int GapEditorDeleteBack( gapeditor_t *p )
	{
	int	c, d;

	if( p == NULL )
		return -1;

	if(( d = GapBufferDeleteBack( &p->Buffer )) <= 0 )
		return -1;

	p->ParagraphEnd--;

	if( p->ParagraphEnd < p->LineEnd )
		p->LineEnd	= p->ParagraphEnd;

	if( d == '\r' || --p->CursorColumn < 0 )
		{
		ssize_t	i, pl;

		i	= GapBufferGetInsertionPoint( &p->Buffer );

		if( d == '\r' )
			/* Find the Paragraph start. */
			for( p->ParagraphStart = i; ( c = GapBufferGetChar( &p->Buffer, p->ParagraphStart - 1 )) > 0 && c != '\r'; p->ParagraphStart-- )
				{}

		/* Calculate the number of lines of the paragraph. */
		pl				= ( i - p->ParagraphStart ) / p->ViewPortWidth;

		/* Calculate the column of the insertion point (and of the cursor too). */
		p->CursorColumn	= ( i - p->ParagraphStart ) % p->ViewPortWidth;
		p->DesiredColumn= p->CursorColumn;

		/* Calculate the line start. */
		p->LineStart	= p->ParagraphStart + pl * p->ViewPortWidth;

		p->LineEnd		= min( p->ParagraphEnd, p->LineStart + p->ViewPortWidth );

		if( --p->CursorLine < 0 )
			{
			p->CursorLine	= 0;
			p->ViewPortStart	= p->LineStart;
			}
		}

	p->DesiredColumn	= p->CursorColumn;

	return 1;
	}
/*============================================================================*/
int GapEditorMoveCursorLeft( gapeditor_t *p )
	{
	int	c, d;

	if( p == NULL )
		return -1;

	if( GapBufferMoveInsertionPoint( &p->Buffer, -1 ) < 0 )
		return 0;

	if(( d = GapBufferGetCharUnderCursor( &p->Buffer )) <= 0 )
		return -1;

	if( d == '\r' || --p->CursorColumn < 0 )
		{
		ssize_t	i, pl;

		i	= GapBufferGetInsertionPoint( &p->Buffer );

		if( d == '\r' )
			{
			/* Find the Paragraph start. */
			for( p->ParagraphStart = i; ( c = GapBufferGetChar( &p->Buffer, p->ParagraphStart - 1 )) > 0 && c != '\r'; p->ParagraphStart-- )
				{}
			p->ParagraphEnd	= i;
			}

		/* Calculate the number of lines of the paragraph. */
		pl				= ( i - p->ParagraphStart ) / p->ViewPortWidth;

		/* Calculate the column of the insertion point (and of the cursor too). */
		p->CursorColumn	= ( i - p->ParagraphStart ) % p->ViewPortWidth;

		/* Calculate the line start. */
		p->LineStart	= p->ParagraphStart + pl * p->ViewPortWidth;

		p->LineEnd		= min( p->ParagraphEnd, p->LineStart + p->ViewPortWidth );

		if( --p->CursorLine < 0 )
			{
			p->CursorLine	= 0;
			p->ViewPortStart	= p->LineStart;
			}
		}

	p->DesiredColumn= p->CursorColumn;

	return 1;
	}
/*============================================================================*/
int GapEditorMoveCursorRight( gapeditor_t *p )
	{
	unsigned	n;
	int			c;

	if( p == NULL )
		return -1;

	if(( c = GapBufferGetCharUnderCursor( &p->Buffer )) <= 0 )
		return -1;

	if( GapBufferMoveInsertionPoint( &p->Buffer, +1 ) < 0 )
		return -1;

	if( c == '\r' )
		{
		p->ParagraphStart	= GapBufferGetInsertionPoint( &p->Buffer );
		/* Find the Paragraph end. */
		for( p->ParagraphEnd = p->ParagraphStart; ( c = GapBufferGetChar( &p->Buffer, p->ParagraphEnd )) > 0 && c != '\r'; p->ParagraphEnd++ )
			{}

		p->LineStart		= p->ParagraphStart;

		/* Find the line end. */
		for( p->LineEnd = p->LineStart, n = 0; p->LineEnd < p->ParagraphEnd && n < p->ViewPortWidth; p->LineEnd++, n++ )
			{}

		p->CursorLine++;
		if( p->CursorColumn >= p->ViewPortWidth )
			p->CursorLine++;
		p->CursorColumn		= 0;
		}
	else
		{
		if( ++p->CursorColumn >= p->ViewPortWidth )
			{
			p->CursorColumn-= p->ViewPortWidth;
			p->LineStart	= GapBufferGetInsertionPoint( &p->Buffer ) - p->CursorColumn;

			/* Find the line end. */
			for( p->LineEnd = p->LineStart + p->CursorColumn, n = p->CursorColumn; p->LineEnd < p->ParagraphEnd && n < p->ViewPortWidth; p->LineEnd++, n++ )
				{}

			p->CursorLine++;
			}
		}

	p->DesiredColumn	= p->CursorColumn;

	while( p->CursorLine >= p->ViewPortHeight )
		{
		p->CursorLine--;
		/* Advance the viewport start to the beginning of the next line. */
		for( n = 0; n < p->ViewPortWidth && ( c = GapBufferGetChar( &p->Buffer, p->ViewPortStart )) > 0 && c != '\r'; n++, p->ViewPortStart++ )
			{}
		if( c == '\r' )
			p->ViewPortStart++;
		}

	return 0;
	}
/*============================================================================*/
int GapEditorMoveCursorUp( gapeditor_t *p )
	{
	ssize_t	i, pl;

	if( p == NULL )
		return -1;

	/* We are at the first line of the text... */
	if( p->LineStart <= 0 )
		{
		/* ...we cannot go further up... */

		/* ...so we position the cursor at the beginning of the line... */
		p->CursorColumn	= 0;
		p->DesiredColumn= p->CursorColumn;

		GapBufferSetInsertionPoint( &p->Buffer, 0 );

		/* ...and return a status telling that the screen doesn't need t be redrawn. */
		return 0;
		}

	/* Set 'i' to the end of the line above (the line we are moving to). */
	i = p->LineStart - 1;

	/* The line we are moving to belongs to a different paragraph... */
	if( GapBufferGetChar( &p->Buffer, i ) == '\r' )
		{
		int		c;

		/* ...let's find the beginning of that paragraph. */
		for( p->ParagraphStart = i; ( c = GapBufferGetChar( &p->Buffer, p->ParagraphStart - 1 )) > 0 && c != '\r'; p->ParagraphStart-- )
			{}
		/* We already know where it ends. */
		p->ParagraphEnd	= i;
		p->LineEnd		= i;
		}
	/* The line we are moving to belongs to the same paragraph... */
	else
		/* ...so there's no '\r' at its end, we must advance 'LineEnd' one character. */
		p->LineEnd		= p->LineStart;

	/* Calculate the number of lines of the paragraph. */
	pl					= ( i - p->ParagraphStart ) / p->ViewPortWidth;

	/* Calculate the line start. */
	p->LineStart		= p->ParagraphStart + pl * p->ViewPortWidth;

	/* Calculate the length of the line. */
	i					= p->LineEnd - p->LineStart;
	/* The previous line is shorter than the column we were in... */
	if( i < p->DesiredColumn )
		/* ...so we must adjust the column. */
		p->CursorColumn	= i;
	else
		p->CursorColumn	= p->DesiredColumn;

	GapBufferSetInsertionPoint( &p->Buffer, p->LineStart + p->CursorColumn );

	/* The cursor ended out of the top of the screen... */
	if( --p->CursorLine < 0 )
		{
		p->CursorLine		= 0;
		p->ViewPortStart	= p->LineStart;

		return 1;
		}

	return 0;
	}
/*============================================================================*/
int GapEditorMoveCursorDown( gapeditor_t *p )
	{
	ssize_t	i, tl;

	if( p == NULL )
		return -1;

	/* We are in the last line of the text... */
	if( p->LineEnd >= ( tl = GapBufferGetTextLength( &p->Buffer )))
		{
		/* ...we cannot go further down... */

		/* ...so we position the cursor at the end of the line... */
		p->CursorColumn	= p->LineEnd - p->LineStart;
		p->DesiredColumn= p->CursorColumn;

		GapBufferSetInsertionPoint( &p->Buffer, tl );

		/* ...and return a status telling that the screen doesn't need t be redrawn. */
		return 0;
		}

	/* The next line belongs to a different paragraph... */
	if( GapBufferGetChar( &p->Buffer, p->LineEnd ) == '\r' )
		{
		int		c;
		if( p->LineEnd - p->LineStart < p->ViewPortWidth || p->CursorColumn >= p->ViewPortWidth )
			{
			i					= p->LineEnd + 1;

			/* We already know where that paragraph starts... */
			p->ParagraphStart	= i;
			p->LineStart		= i;

			/* ...let's find its end. */
			for( p->ParagraphEnd = i; ( c = GapBufferGetChar( &p->Buffer, p->ParagraphEnd )) > 0 && c != '\r'; p->ParagraphEnd++ )
				{}

			if( p->CursorColumn >= p->ViewPortWidth )
				p->CursorLine++;
			}
		else
			{
			i					= p->LineEnd;
			p->LineStart		= p->LineEnd;
			}
		}
	/* The next line belongs to the same paragraph... */
	else
		{
		i					= p->LineEnd;
		p->LineStart		= p->LineEnd;
		}

	p->LineEnd				= min( p->ParagraphEnd, p->LineStart + p->ViewPortWidth );

	/* Calculate the length of the line. */
	i						= p->LineEnd - p->LineStart;
	/* The next line is shorter than the column we were in... */
	if( i < p->DesiredColumn )
		/* ...so we must adjust the column. */
		p->CursorColumn	= i;
	else
		p->CursorColumn = p->DesiredColumn;

	GapBufferSetInsertionPoint( &p->Buffer, p->LineStart + p->CursorColumn );

	p->CursorLine++;

	while( p->CursorLine >= p->ViewPortHeight )
		{
		int	c, n;

		p->CursorLine--;
		/* Advance the viewport start to the beginning of the next line. */
		for( n = 0; n < p->ViewPortWidth && ( c = GapBufferGetChar( &p->Buffer, p->ViewPortStart )) > 0 && c != '\r'; n++, p->ViewPortStart++ )
			{}
		if( c == '\r' )
			p->ViewPortStart++;
		}

	return 0;
	}
/*============================================================================*/
int GapEditorMoveToTextStart( gapeditor_t *p )
	{
	if( p == NULL )
		return -1;

	GapBufferSetInsertionPoint( &p->Buffer, 0 );
	p->CursorColumn		= 0;
	p->DesiredColumn	= p->CursorColumn;
	p->CursorLine		= 0;
	p->ViewPortStart	= 0;
	p->ParagraphStart	= 0;
	for( p->ParagraphEnd = p->ParagraphStart; p->ParagraphEnd < p->Buffer.TextLength && GapBufferGetChar( &p->Buffer, p->ParagraphEnd ) != '\r'; p->ParagraphEnd++ )
		{}
	p->LineStart		= 0;
	for( p->LineEnd = p->LineStart; p->LineEnd < p->Buffer.TextLength && ( p->LineEnd - p->LineStart ) < p->ViewPortWidth && GapBufferGetChar( &p->Buffer, p->LineEnd ) != '\r'; p->LineEnd++ )
		{}

	return 1;
	}
/*============================================================================*/
int GapEditorMoveToTextEnd( gapeditor_t *p )
	{
	ssize_t	n;
	int		c, lines, totallines, tl;

	if( p == NULL )
		return -1;

	tl	= GapBufferGetTextLength( &p->Buffer );

	if( tl <= 0 )
		{
		p->ParagraphStart	= 0;
		p->ParagraphEnd		= 0;
		p->LineStart		= 0;
		p->LineEnd			= 0;
		p->ViewPortStart	= 0;
		p->CursorLine		= 0;
		p->CursorColumn		= 0;
		p->DesiredColumn	= 0;

		return 0;
		}

	GapBufferSetInsertionPoint( &p->Buffer, tl );

	p->ParagraphEnd	= tl;

	for( p->ParagraphStart = p->ParagraphEnd; p->ParagraphStart > 0 && ( c = GapBufferGetChar( &p->Buffer, p->ParagraphStart - 1 )) > 0 && c != '\r'; p->ParagraphStart-- )
		{}

	/* Calculate how many lines the last paragraph occupies. */
	n				= ( p->ParagraphEnd - p->ParagraphStart + p->ViewPortWidth - 1 ) / p->ViewPortWidth;
	/* Calculate how many characters there are in the last line of the last paragraph. */
	p->CursorColumn	= ( p->ParagraphEnd - p->ParagraphStart ) % p->ViewPortWidth;
	p->DesiredColumn= p->CursorColumn;

	for( totallines	= 0, lines = n; p->ParagraphStart > 0 && lines < p->ViewPortHeight; )
		{
		p->ParagraphEnd = p->ParagraphStart - 1;

		for( p->ParagraphStart = p->ParagraphEnd; ( c = GapBufferGetChar( &p->Buffer, p->ParagraphStart - 1 )) > 0 && c != '\r'; p->ParagraphStart-- )
			{}

		/* Calculate how many lines the last paragraph occupies. */
		n				= ( p->ParagraphEnd - p->ParagraphStart ) / p->ViewPortWidth + 1;
		totallines	   += n;
		lines			= min( p->ViewPortHeight, lines + n );
		}

	if( lines < p->ViewPortHeight )
		{
		p->ViewPortStart	= 0;
		p->CursorLine		= lines - 1;
		p->LineStart		= p->ParagraphStart;
		p->LineEnd			= min( p->ParagraphEnd, p->LineStart + p->ViewPortWidth );
		}
	else
		{
		p->ViewPortStart	= p->ParagraphStart + ( p->ViewPortHeight + n - totallines ) * p->ViewPortWidth;
		p->CursorLine		= p->ViewPortHeight - 1;
		p->LineStart		= p->ViewPortStart;
		for( p->LineEnd = p->LineStart, n = 0; p->LineEnd < p->ParagraphEnd && n < p->ViewPortWidth; p->LineEnd++, n++ )
			{}
		}

	return 1;
	}
/*============================================================================*/
int GapEditorMoveToLineStart( gapeditor_t *p )
	{
	if( p == NULL )
		return -1;

	GapBufferSetInsertionPoint( &p->Buffer, p->LineStart );
	p->CursorColumn		= 0;
	p->DesiredColumn	= p->CursorColumn;

	return 0;
	}
/*============================================================================*/
int GapEditorMoveToLineEnd( gapeditor_t *p )
	{
	if( p == NULL )
		return -1;

	GapBufferSetInsertionPoint( &p->Buffer, p->LineEnd );
	p->CursorColumn		= p->LineEnd - p->LineStart;
	p->DesiredColumn	= p->CursorColumn;

	return 0;
	}
/*============================================================================*/
