If Unit Tests don't compile try these things:

- Make sure Boost 1.68 is installed properly
--Folder stored in c:\Program Files\Boost

-Go to the build folder -> _deps -> freetype-src - CMakeLists.txt:
--Scroll down to cmake_minimum_required function. On line 113 roughly.
--Change the argument in this function to "Version 3.5"
--Rebuild the file
