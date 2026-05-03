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
#if			!defined __TEXTEDITOR_H__
#define __TEXTEDITOR_H__
/*============================================================================*/
#include "GapBuffer.h"
/*============================================================================*/
typedef struct
	{
	gapbuffer_t	Buffer;

	unsigned	ViewPortWidth;
	unsigned	ViewPortHeight;
	unsigned	ViewPortStart;

	ssize_t		CursorLine;
	ssize_t		CursorColumn;
	ssize_t		DesiredColumn;

	unsigned	ParagraphStart;
	unsigned	ParagraphEnd;

	unsigned	LineStart;
	unsigned	LineEnd;
	} gapeditor_t;
/*============================================================================*/
int	GapEditorInit				( gapeditor_t *p, char *Buffer, ssize_t BufferLength, unsigned w, unsigned h );
int	GapEditorInsertChar			( gapeditor_t *p, char c );
int	GapEditorDeleteFwd			( gapeditor_t *p );
int	GapEditorDeleteBack			( gapeditor_t *p );
int	GapEditorMoveCursorLeft		( gapeditor_t *p );
int	GapEditorMoveCursorRight	( gapeditor_t *p );
int	GapEditorMoveCursorUp		( gapeditor_t *p );
int	GapEditorMoveCursorDown		( gapeditor_t *p );
int	GapEditorMoveToTextStart	( gapeditor_t *p );
int GapEditorMoveToTextEnd		( gapeditor_t *p );
int GapEditorMoveToLineStart	( gapeditor_t *p );
int	GapEditorMoveToLineEnd		( gapeditor_t *p );
/*============================================================================*/
#endif	/*	!defined __TEXTEDITOR_H__ */
/*============================================================================*/
