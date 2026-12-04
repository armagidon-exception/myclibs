add_executable(wordcount wordcount.c)
target_link_libraries(wordcount PRIVATE myclibs)
myclibs_set_compile_options(wordcount)
