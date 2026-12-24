# (PlatformIO finds the libraries it was given by itself)
idf_component_register(SRCS "main.cpp" "uix_sources.cpp"
    INCLUDE_DIRS "." "../../uix/src" "../../espmon" "../../espmon_bench/common")
