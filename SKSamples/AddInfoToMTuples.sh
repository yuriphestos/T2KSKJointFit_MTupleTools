#!/bin/bash
# Usage: bash AddInfoToMTuples.sh [files at a time, default 1]
# Run in SKSamples after splitMC_AddFFF.C, with the spline stack loaded.
# Runs add_info_to_mtuples of OAGenWeightsApps on every file of SplitMC. It adds the branches DeltaPForEmiss0 and isSRC,
# which MaCh3 reads. The results go to SplitMC_addinfo, one log per file to logs_addinfo. SplitMC is only read.
# Needs OAGenWeightsApps at commit c1608fd or later: with tag 24.12 the output of a long file repeats one event.
mkdir -p SplitMC_addinfo logs_addinfo
ls SplitMC | grep '\.root$' | xargs -P ${1:-1} -n 1 bash -c 'add_info_to_mtuples -s SplitMC/$0 -o SplitMC_addinfo/$0 > logs_addinfo/${0%.root}.log 2>&1; echo "$0 exit $?"'