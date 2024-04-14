#pragma once          // Include guard to ensure header is included only once
#include<iostream>    // Include the iostream library for input and output operations
#include<vector>      // Include the vector library for using vectors

#include"file.hpp"    // Include the custom file header file

using namespace std; // Using the standard namespace for convenience

// Function to sort and reverse the vector based on size or extension
void on_switch(vector<file>&, bool, bool);

// Function to check if a specific switch is present in the command line arguments
bool check_switch(char c, int argc, char* argv[]);

// Function to display help information if help switch is present
void switch_help(int, char* []);

// Function to format and display file information
void format_file(const vector<file>&);