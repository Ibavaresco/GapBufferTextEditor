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
--============================================================================*/
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <conio.h>
#include <ctype.h>
#include <stdint.h>
#include <string.h>
#include "TextEditor.h"
/*============================================================================*/
void gotoxy( int x, int y )
	{
    CONSOLE_SCREEN_BUFFER_INFO	csbi;
    HANDLE						hStdOut	= GetStdHandle( STD_OUTPUT_HANDLE );

    // Get current screen buffer info
    GetConsoleScreenBufferInfo( hStdOut, &csbi );

    if( abs( x ) > csbi.dwSize.X || abs( y ) > csbi.dwSize.Y )
		return;

    if( x == 0 )
		x	= csbi.dwCursorPosition.X + 1;

    if( y == 0 )
		y	= csbi.dwCursorPosition.Y + 1;

	if( x < 0 )
		x	= csbi.dwSize.X + x;

	if( y < 0 )
		y	= csbi.dwSize.Y + y;

	SetConsoleCursorPosition( hStdOut, (COORD){ .X = x - 1, .Y = y - 1 } );
	}
/*============================================================================*/
void cursorcontrol( int v )
	{
	CONSOLE_CURSOR_INFO			cursorInfo;
	HANDLE						hStdOut	= GetStdHandle( STD_OUTPUT_HANDLE );

	GetConsoleCursorInfo( hStdOut, &cursorInfo );
	cursorInfo.bVisible	= v != 0;
	SetConsoleCursorInfo( hStdOut, &cursorInfo );
	}
/*============================================================================*/
void clrscr()
	{
    CONSOLE_SCREEN_BUFFER_INFO	csbi;
    HANDLE						hStdOut	= GetStdHandle( STD_OUTPUT_HANDLE );
    COORD						coord	= { 0, 0 };
    DWORD						count;

    // Get current screen buffer info
    GetConsoleScreenBufferInfo( hStdOut, &csbi );

    // Fill the entire screen buffer with spaces
    FillConsoleOutputCharacter( hStdOut, ' ', csbi.dwSize.X * csbi.dwSize.Y, coord, &count );

    // Reset the cursor position to the top-left
    SetConsoleCursorPosition( hStdOut, coord );
	}
/*============================================================================*/
void ShowTextScreen( int x, int y, const gapeditor_t *p )
	{
//	static int	FlipFlop	= 0;
	ssize_t		Position;
	int			c, i;

	gotoxy( x, y );

	printf( "+" );
	for( i = 0; i < p->ViewPortWidth; i++ )
		printf( "-" );
	printf( "+\n" );

	for( Position = p->ViewPortStart, y = 1; y <= p->ViewPortHeight; y++ )
		{
		printf( "|" );
		for( x = 1; x <= p->ViewPortWidth && ( c = GapBufferGetChar( &p->Buffer, Position )) > 0 && c != '\r'; x++, Position++ )
			putch( c );
		if( c == '\r' )
			Position++;
		for( ; x <= p->ViewPortWidth; x++ )
			putch( /*FlipFlop ? '@' : '#'*/ ' ' );
		printf( "|\n" );
		}
	printf( "+" );
	for( i = 0; i < p->ViewPortWidth; i++ )
		printf( "-" );
	printf( "+" );
//	FlipFlop = !FlipFlop;
	}
/*============================================================================*/
void PrintBuffer( int x, int y, const gapeditor_t *p )
	{
	int	i, j;

	if( p == NULL )
		return;

	ssize_t	lines;

	lines	= ( GapBufferGetBufferSize( &p->Buffer ) + p->ViewPortWidth - 1 ) / p->ViewPortWidth;
	gotoxy( x, y );

	printf( "+" );
	for( i = 0; i < p->ViewPortWidth; i++ )
		printf( "-" );
	printf( "+\n" );
	for( j = 0; j < lines; j++ )
		{
		printf( "|" );
		for( i = 0; i < p->ViewPortWidth; i++ )
			{
			char	c = p->Buffer.Buffer[j*p->ViewPortWidth+i];
			printf( "%c", isgraph( c ) || c == ' ' ? p->Buffer.Buffer[j*p->ViewPortWidth+i] : '.' );
			}
		printf( "|\n" );
		}
	printf( "+" );
	for( i = 0; i < p->ViewPortWidth; i++ )
		printf( "-" );
	printf( "+" );
	}
/*============================================================================*/
typedef enum
	{
	KEY_CONTROL_C		= 0x003,
	KEY_BACKSPACE		= 0x008,
	KEY_ESCAPE			= 0x01b,

	/* 47 */ KEY_HOME	= 0x100,
	/* 48 */ KEY_UP,
	/* 49 */ KEY_PAGE_UP,
	/* 4b */ KEY_LEFT,
	/* 4d */ KEY_RIGHT,
	/* 4f */ KEY_END,
	/* 50 */ KEY_DOWN,
	/* 51 */ KEY_PAGE_DOWN,
	/* 52 */ KEY_INSERT,
	/* 53 */ KEY_DELETE,

	/* 73 */ KEY_CONTROL_LEFT,
	/* 74 */ KEY_CONTROL_RIGHT,
	/* 75 */ KEY_CONTROL_END,
	/* 76 */ KEY_CONTROL_PAGE_DOWN,
	/* 77 */ KEY_CONTROL_HOME,
	/* 84 */ KEY_CONTROL_PAGE_UP,
	/* 8d */ KEY_CONTROL_UP,
	/* 91 */ KEY_CONTROL_DOWN,
	/* 92 */ KEY_CONTROL_INSERT,
	/* 93 */ KEY_CONTROL_DELETE
	} keys_t;
/*============================================================================*/
int GetChar( void )
	{
	int	c;

	while( 1 )
		{
		if(( c = getch() ) == 0xe0 || c == 0x00 )
			{
			switch( getch() )
				{
				case 0x47:
					return KEY_HOME;
				case 0x48:
					return KEY_UP;
				case 0x49:
					return KEY_PAGE_UP;
				case 0x4b:
					return KEY_LEFT;
				case 0x4d:
					return KEY_RIGHT;
				case 0x4f:
					return KEY_END;
				case 0x50:
					return KEY_DOWN;
				case 0x51:
					return KEY_PAGE_DOWN;
				case 0x52:
					return KEY_INSERT;
				case 0x53:
					return KEY_DELETE;
				case 0x73:
					return KEY_CONTROL_LEFT;
				case 0x74:
					return KEY_CONTROL_RIGHT;
				case 0x75:
					return KEY_CONTROL_END;
				case 0x76:
					return KEY_CONTROL_PAGE_DOWN;
				case 0x77:
					return KEY_CONTROL_HOME;
				case 0x84:
					return KEY_CONTROL_PAGE_UP;
				case 0x8d:
					return KEY_CONTROL_UP;
				case 0x91:
					return KEY_CONTROL_DOWN;
				case 0x92:
					return KEY_CONTROL_INSERT;
				case 0x93:
					return KEY_CONTROL_DELETE;
				}
			}
		else
			return c;
		}
	}
/*============================================================================*/
/*============================================================================*/
/*============================================================================*/
/*============================================================================*/
int main( void )
	{
	char		Buffer[1000];
	gapeditor_t	Editor;
	int			i;

	GapEditorInit( &Editor, Buffer, sizeof Buffer, 50, 15 );

	for( i = ' '; i < 127; i++ )
		GapEditorInsertChar( &Editor, i );

	while( 1 )
		{
		int	c	= 0;

		gotoxy( 1 , 1 );
		printf( "SZ=%5u LN=%5u VS=%5u IP=%5u PS=%5u PE=%5u LS=%5u LE=%5u CL=%5u CC= %5u\n",
				(unsigned)Editor.Buffer.BufferSize, (unsigned)Editor.Buffer.TextLength, (unsigned)Editor.ViewPortStart, (unsigned)Editor.Buffer.InsertPosition,
				Editor.ParagraphStart, Editor.ParagraphEnd, Editor.LineStart, Editor.LineEnd,
				(unsigned)Editor.CursorLine, (unsigned)Editor.CursorColumn );
		ShowTextScreen( 1, 2, &Editor );
		PrintBuffer( 1, 4 + Editor.ViewPortHeight, &Editor );

		gotoxy( 2 + Editor.CursorColumn, 3 + Editor.CursorLine );
		cursorcontrol( 1 );
		c	= GetChar();
		cursorcontrol( 0 );
		switch( c )
			{
			case KEY_CONTROL_C:
			case KEY_ESCAPE:
				return 0;

			case KEY_DELETE:
				GapEditorDeleteFwd( &Editor );
				break;
			case KEY_BACKSPACE:
				GapEditorDeleteBack( &Editor );
				break;
			case KEY_CONTROL_HOME:
				GapEditorMoveToTextStart( &Editor );
				break;
			case KEY_CONTROL_END:
				GapEditorMoveToTextEnd( &Editor );
				break;
			case KEY_HOME:
				GapEditorMoveToLineStart( &Editor );
				break;
			case KEY_END:
				GapEditorMoveToLineEnd( &Editor );
				break;
			case KEY_LEFT:
				GapEditorMoveCursorLeft( &Editor );
				break;
			case KEY_RIGHT:
				GapEditorMoveCursorRight( &Editor );
				break;
			case KEY_UP:
				GapEditorMoveCursorUp( &Editor );
				break;
			case KEY_DOWN:
				GapEditorMoveCursorDown( &Editor );
				break;

			default:
				if( c != 0x00 && isascii( c ))
					GapEditorInsertChar( &Editor, c );
				break;
			}
		}
	return 0;
	}
/*============================================================================*/
