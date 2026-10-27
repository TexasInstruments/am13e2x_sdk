# ~~~
# Helper script to run sysconfig and filter out "info:" messages from output.
# This is a workaround until PMUX-4757 is resolved to add a sysconfig CLI arg to suppress info messages natively.
#
# This script:
# - Runs sysconfig via execute_process
# - Filters out lines containing "info:" (case insensitive)
# - Displays remaining output
# - Fails with FATAL_ERROR if sysconfig returns non-zero exit code
# ~~~
execute_process(COMMAND ${SYSCFG_NODE} ${SYSCFG_PATH}/dist/cli.js --product ${PRODUCT_JSON} --quiet --treatWarningsAsErrors --output ${OUTPUT_DIR} ${INPUT_FILE}
                RESULT_VARIABLE result
                OUTPUT_VARIABLE output
                ERROR_VARIABLE output)

# Filter and display non-info lines
string(REGEX
       REPLACE "[^\n]*[Ii]nfo:[^\n]*\n?"
               ""
               filtered_output
               "${output}")
if(filtered_output)
    message("${filtered_output}")
endif()

if(NOT
   result
   EQUAL
   0)
    message(FATAL_ERROR "SysConfig failed with exit code ${result}")
endif()
