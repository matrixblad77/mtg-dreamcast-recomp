dreamcomp_add_port(mtg
  TITLE "Magic: The Gathering"
  OUTPUT_NAME magic-the-gathering-recomp
  SOURCES ${PROJECT_SOURCE_DIR}/src/mtg.cpp
          ${PROJECT_SOURCE_DIR}/src/mtg_port_version.cpp)

# Opt-in differential test. The production launcher has no test dependency.
option(MTG_DISC_PROBE "Build the imported-disc differential test" OFF)
if(MTG_DISC_PROBE)
  add_executable(mtg_compare_discs ${PROJECT_SOURCE_DIR}/tests/compare_disc_readers.cpp)
  target_compile_features(mtg_compare_discs PRIVATE cxx_std_17)
  target_link_libraries(mtg_compare_discs PRIVATE dream_runtime)
endif()
