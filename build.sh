#!/bin/bash

function main()
{

#set -x

  local debug=0;

  local executable_name="nidavellir";
  local include_dirs="$PWD/include/";
  local c_files=$(find -name "*.c");

  local copts='-funsigned-char';
# local additional_warnings="-Wconversion -fanalyzer"; 
  local debug_lvl='-g0';
  local optimization='-O2 -flto';
  local opts="";

  if [[ ${debug} -eq 1 ]]; then
    debug_lvl="-g2";
    warnings="-Wall -Wextra -Wmissing-include-dirs -Wdouble-promotion -Wignored-qualifiers -Wswitch-default -Wuninitialized -Wnull-dereference";
    optimization="-O0";
    local misc='-aux-info aux.txt' # -H;
  fi

  opts="${debug_lvl} ${warnings} ${optimization} ${misc} -std=c11 -pedantic";

  gcc ${opts} -I "${include_dirs}" -I "${PWD}/tools/" ${copts} ${c_files} --output ${executable_name};
}

main;
