# Usage: sh HaddMC_500yr.sh [sk4|sk5]. Merges the five FC files of the unified selection. Without an argument: sk4.
# The output keeps its name although it now holds FC events only: the split macro, the spline configs and MaCh3 use that name.
P=${1:-sk4}
hadd ${P}_fcmc_tau_pcmc_ummc_fQv4r0_sf_minituple_500yr.root ${P}_fcmc_combined_fitQunv4r0c_20261127_unified_[1-5].root