
# File Usage Listing Tool 

#### RUN cmd in type fileusage -->

## Introduction

This C++ 20 Windows console application lists file usage, counting files and totaling their sizes, grouped by file extension.

## Program Interfaces
Command-line Interface
The program should be executed with the following command-line interface:

` fileusage [-switches] [--help] [folder] `

## Usage

- switches:
- h: Display help.
- r: Reverse order of listing.
- s: Sort by size.
- x: Regex (limit the search to files matching a regex expression).
- --help: Display help.
- folder: Root directory.

Files are listed in alphabetical order of their extension.

## Switches
The program will output the following properties for each input:

- h: Show help usage for running the program.
- r: List files in reverse order.
- s: Sort files by ascending file size (or descending if the r switch is also provided).
- x: Limit the search to only files matching the extensions specified by a regex expression (e.g., -x "\.(docx|xlsx)").

#### Default Behavior:

If no switches or folder are specified, the program will run recursively in the current directory, showing files of all types listed in alphabetical order by extension without the directory listing.
