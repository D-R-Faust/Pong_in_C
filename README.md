/*******************************************************************************************
*   Welcome to my C implementation of Pong!
*
*   To run this game, you have to compile it.
*   1) install raylib on your machine.
*   2) in terminal type:    gcc main.c -lraylib -lm
*   3) in terminal type:    ./a.out
*
*   If you want to expand or improve on this, you can trouble shoot like if you have
*   gcc install:
*       # Build with debug symbols
*       gcc -g -O0 -Wall -Wextra -o pong pong.c
*       # Start gdb
*       gdb ./pong
*       # Common gdb commands
*       break main               # breakpoint at start of main()
*       break pong.c:45          # breakpoint at line 45
*       run                      # start program
*       next                     # step over
*       step                     # step into
*       continue                 # resume
*       print variable_name      # inspect a variable
*       watch variable_name      # break when it changes
*       info locals              # list locals
*       quit                     # exit gdb
*
*   Example originally created with raylib Version 5.5 (As of 1/11/2026)
********************************************************************************************/
