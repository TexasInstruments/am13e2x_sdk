# Flash Programming

## Brief

Demonstrates flash memory programming and erasing operations on Bank 1 while the application executes from Bank 0.

## Details

This example loads the application in Bank 0 and demonstrates the use of Flash APIs to erase and program
Bank 1. Since the application code resides in Bank 0, all flash operations safely target Bank 1 without
affecting the running code.

## External connections
