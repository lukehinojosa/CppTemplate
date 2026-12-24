# Writes which functions a Windows library offers to others: every one of ours that isn't in a header. Those in headers,
# such as all of the standard library's templates, are compiled into whatever uses them, and listing them as well would
# take more names than a library can have.
#
#     cmake -DOBJECTS=<file listing the compiled files> -DOUT=<name>.def -P ListExports.cmake

cmake_minimum_required(VERSION 3.24)

execute_process(COMMAND "${CMAKE_COMMAND}" -E __create_def "${OUT}.all" "${OBJECTS}" RESULT_VARIABLE failed)
if(failed)
    message(FATAL_ERROR "The names in ${OBJECTS} couldn't be read.")
endif()
file(READ "${OUT}.all" names)
string(REGEX REPLACE "EXPORTS[ \t\r]*\n" "" names "${names}")
string(REGEX MATCHALL "[^\r\n]+" names "${names}")
list(FILTER names EXCLUDE REGEX "<lambda|^[ \t]*__") # Functions without a name of their own, and the compiler's
list(FILTER names EXCLUDE REGEX "^[ \t]*(\\?\\?_?[0-9A-Z]\\?[$]|\\?[A-Za-z_0-9]+@\\?[$]|\\?\\?[$]\\?)") # In class templates
list(FILTER names EXCLUDE REGEX "@std@@Y|\\?\\?_R|@Concurrency@@") # The standard library's
list(SORT names)
list(JOIN names "\n" names)
file(CONFIGURE OUTPUT "${OUT}" CONTENT "EXPORTS\n@names@\n" @ONLY)
