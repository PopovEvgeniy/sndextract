                              SND EXTRACT

                    Mugen sound extractor by Popov Evgeniy Alekseyevich

                             Version 2.8

The program description.

This program lets you extract sounds from games that are built on the MUGEN game engine.
This program takes a target file name as the command-line argument.

Exit codes.

0: The operation was successfully completed.
1: The input file name is empty.
2: The output file name is empty.
3: Can't open the input file.
4: Can't create the output file.
5: Can't close the output file correctly.
6: Can't read data!
7: Can't write data!
8: Can't get the current position.
9: Can't jump to the target offset.
10: Can't allocate memory.
11: The invalid format.
12: Can't get the file size!
13: Can't rewind the file!
14: The file is too big.
15: The command-line arguments are invalid!

License.

This program is distributed under the GNU GENERAL PUBLIC LICENSE (version 2 or later) terms.

The supported operating system list.

This program can be built under one of the following operating systems:

Unix-like system.
Haiku.
Microsoft Windows 2000 or higher.

The source code.

The code was compiled under Open Watcom.
But you can do it with any modern C compiler.
The source code can be compiled for a wide range of operating systems, but you need to create a makefile or a build script by yourself.
I provide only two things: the binary file for Windows and the makefile for Linux.

Install and uninstall under Linux.

Follow these steps:

1. Extract the content of the source code archive.
2. Open a terminal and go to the source code directory.
3.
Run as root to install: make install
Run as root to uninstall: make uninstall

Version history.

1.0-1.9.2.5: The internal unstable builds.
1.9.2.6: The first stable version.
1.9.2.7: The first public version.
1.9.2.8: The experimental build.
1.9.2.9-2.2.3: The stable branch.
2.2.4-2.3: The small changes.
2.3.1: The source code has been improved. Linux support has been added.
2.3.1.0.1: The documentation has been updated.
2.3.2-2.3.5: The small changes.
2.3.5.1: The makefile has been updated.
2.3.6-2.3.9: The small changes.
2.4: The small bug has been fixed.
2.4.0.1-2.4.0.2: The makefile has been updated.
2.5-2.5.4: Small changes.
2.5.5: Visual C++ support has been improved.
2.5.5.1: The documentation has been updated.
2.5.6: The small changes.
2.5.6.1-2.5.6.2: The documentation has been updated.
2.5.7: The source code was recompiled under Tiny C Compiler.
2.5.7.1: The makefile has been updated.
2.5.8-2.5.9: The small changes.
2.5.9.1: The documentation has been updated.
2.6: The small changes.
2.6.0.1: The documentation has been updated.
2.6.1: The extraction process has been improved.
2.6.2-2.6.6: The small changes.
2.6.7: The file processing has been improved.
2.6.8: The small changes.
2.6.9-2.7: The small bug has been fixed.
2.7.1-2.7.2: The small changes.
2.7.3-2.7.4: The file processing has been improved.
2.7.5-2.7.6: The small changes.
2.7.7: The file processing has been improved.
2.7.7.1: The documentation has been updated.
2.7.8-2.7.9: The file processing has been improved.
2.8: The path processing has been improved.