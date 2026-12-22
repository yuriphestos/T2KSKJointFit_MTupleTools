#include <cmath>

int AddWeightToMTuple(TString MTupleFileName, TString MTupleTreeName, TString MTupleBranchName, TString WeightFileName, TString WeightTreeName, TString WeightBranchName, int SizeOfArrayToCopy, std::vector<int> IndiciesToCopy)
{
  std::cout << "MTupleFile   = " << MTupleFileName << std::endl;
  std::cout << "MTupleBranch = " << MTupleTreeName << std::endl;
  std::cout << "WeightFile   = " << WeightFileName << std::endl;
  std::cout << "WeightTree   = " << WeightTreeName << std::endl;
  std::cout << "WeightName   = " << WeightBranchName << std::endl;

  TFile *WeightFile = new TFile(WeightFileName.Data(),"READ");
  if (WeightFile->IsZombie()) {
    std::cout << "Weight File not found. Given:" << WeightFileName << std::endl;
    throw;
  }

  TTree *WeightTree = (TTree*)WeightFile->Get(WeightTreeName.Data());
  if (!WeightTree) {
    std::cout << "Weight Tree not found. Given:" << WeightTreeName << std::endl;
    throw;
  }

  TFile *MTupleFile = new TFile(MTupleFileName.Data(),"UPDATE");
  if (MTupleFile->IsZombie()) {
    std::cout << "MTuple File not found. Given:" << MTupleFileName << std::endl;
    throw;
  }
  TTree *MTupleTree = (TTree*)MTupleFile->Get(MTupleTreeName.Data());
  if (!MTupleTree) {
    std::cout << "MTuple Tree not found. Given:" << MTupleTreeName << std::endl;
    throw;
  }

  if (MTupleTree->GetBranch(MTupleBranchName.Data())) {
    std::cout << "Error: " << MTupleBranchName << " is already in " << MTupleFileName << ". Not adding it twice. Exitting" << std::endl;
    throw;
  }

  std::cout << "Entries: -----------------" << std::endl;
  std::cout << "MTuple  = " << std::setw(10) << MTupleTree->GetEntries() << std::endl;
  std::cout << "Weights = " << std::setw(10) << WeightTree->GetEntries() << std::endl;

  if (MTupleTree->GetEntries()!=WeightTree->GetEntries()) {
    std::cout << "Error: Number of entries not equal to number of weights. Exitting" << std::endl;
    throw;
  }

  Float_t* Variable = new Float_t[IndiciesToCopy.size()];
  TString BranchTitle = Form("Weight[%i]/F",int(IndiciesToCopy.size()));
  TBranch* MTupleBranch = (TBranch*)MTupleTree->Branch(MTupleBranchName.Data(),Variable,BranchTitle.Data());

  Float_t* WeightArray = new Float_t[SizeOfArrayToCopy];
  std::cout << "Getting '" << WeightBranchName << "' from '" << WeightTreeName << "' in " << WeightFileName << " and saving it as " << MTupleBranchName << std::endl;
  WeightTree->SetBranchAddress(WeightBranchName.Data(),WeightArray);

  for (int entry=0;entry<MTupleTree->GetEntries();entry++)
    {
      WeightTree->GetEntry(entry);

      for (int iVar=0;iVar<IndiciesToCopy.size();iVar++) {
	Variable[iVar] = WeightArray[IndiciesToCopy[iVar]];
      }

      MTupleBranch->Fill();
    }

  MTupleFile->cd();
  MTupleTree->Write("", TObject::kOverwrite);
  MTupleFile->Close();
  WeightFile->Close();

  return 1;

}

int GetNumberOfWeights(TString WeightFileName, TString WeightTreeName, TString WeightBranchName)
{
  TFile *WeightFile = new TFile(WeightFileName.Data(),"READ");
  if (WeightFile->IsZombie()) {
    std::cout << "Weight File not found. Given:" << WeightFileName << std::endl;
    throw;
  }

  TTree *WeightTree = (TTree*)WeightFile->Get(WeightTreeName.Data());
  if (!WeightTree) {
    std::cout << "Weight Tree not found. Given:" << WeightTreeName << std::endl;
    throw;
  }

  TLeaf *WeightLeaf = WeightTree->GetLeaf(WeightBranchName.Data());
  if (!WeightLeaf) {
    std::cout << "Weight Branch not found. Given:" << WeightBranchName << std::endl;
    throw;
  }

  int nWeights = WeightLeaf->GetLen();
  WeightFile->Close();

  return nWeights;
}

void AddAtmpdFriendWeightsToMTuple(TString WeightFileName, TString MTupleFileName) {

  TString MTupleTreeName = "atm_minituple";
  TString MTupleBranchName;

  TString WeightTreeName = "atmpdsys";
  TString WeightBranchName = "SystValue";

  TString MTupleDir = "./";
  TString WeightDir = "./";

  /*
  *********************************************
  *    Row   *                      ErrorName *
  *********************************************
  *        0 *                     K_pi_ratio *
  *        1 *                        nu_path *
  *        2 *     relative_norm_FC_multi_GeV *
  *        3 *        relative_norm_PC_UpStop *
  *        4 *        up_stop_thru_separation *
  *        5 *              upstop_energy_cut *
  *        6 *            nonshowering_bg_sub *
  *        7 *                  upstop_bg_sub *
  *        8 * PC_stop_through_separation_top *
  *        9 *                 solar_activity *
  *       10 *               showering_bg_sub *
  *       11 *    shower_nonshower_separation *
  *       12 * PC_stop_through_separation_bar *
  *       13 * PC_stop_through_separation_bot *
  *       14 *                  dis_q2_high_W *
  *       15 *                  theta13_error *
  *       16 *                   solDm2_error *
  *       17 *                  theta12_error *
  *       18 *                  t2k_m23_error *
  *       19 *                  t2k_s23_error *
  *       20 *            matter_effect_error *
  *       21 *                   dis_had_mult *
  *       22 *               dis_q2_vec_low_W *
  *       23 *               dis_q2_axi_low_W *
  *       24 *                fcstopmu_bg_sub *
  *       25 *               nue_cc1pi_genmom *
  */

  int nWeights = GetNumberOfWeights(WeightDir+WeightFileName,WeightTreeName,WeightBranchName);
  std::cout << WeightBranchName << " has " << nWeights << " values per event" << std::endl;

  int Index_dis_had_mult, Index_dis_q2_vec_low_W, Index_dis_q2_axi_low_W, Index_fcstopmu_bg_sub;
  if (nWeights==19) {
    Index_dis_had_mult = 15;
    Index_dis_q2_vec_low_W = 16;
    Index_dis_q2_axi_low_W = 17;
    Index_fcstopmu_bg_sub = 18;
  }
  else if (nWeights==26) {
    Index_dis_had_mult = 21;
    Index_dis_q2_vec_low_W = 22;
    Index_dis_q2_axi_low_W = 23;
    Index_fcstopmu_bg_sub = 24;
  }
  else {
    std::cout << "Unknown layout of " << WeightBranchName << ": " << nWeights << " values per event. Known layouts have 19 or 26. Exitting" << std::endl;
    throw;
  }

  std::vector<int> IndiciesToCopy_1(5);
  IndiciesToCopy_1[0] = 0; //k_pi_ratio
  IndiciesToCopy_1[1] = 1; //nu_path
  IndiciesToCopy_1[2] = 9; //solar_activity
  IndiciesToCopy_1[3] = 2; //Relative_norm_FC_MultiGeV
  IndiciesToCopy_1[4] = 3; //Relative_norm_PC_UpStop  

  MTupleBranchName = "wgts_AtmFluxWeights";
  AddWeightToMTuple(MTupleDir+MTupleFileName,MTupleTreeName,MTupleBranchName,WeightDir+WeightFileName,WeightTreeName,WeightBranchName,nWeights,IndiciesToCopy_1);

  std::vector<int> IndiciesToCopy_2(10);
  IndiciesToCopy_2[0] = 4; //Upstop_Thru_Separation
  IndiciesToCopy_2[1] = 5; //Upstop_Energy_cut
  IndiciesToCopy_2[2] = 6; //Non_showering_bg_sub
  IndiciesToCopy_2[3] = 7; //Upstop_bg_sub
  IndiciesToCopy_2[4] = 8; //PC_Stop_Thru_Separation
  IndiciesToCopy_2[5] = 10; //Showering_bg_sub
  IndiciesToCopy_2[6] = 11; //Showering_NonShowering_Separation
  IndiciesToCopy_2[7] = 12; //PC_Stop_Thru_Separation_Bar
  IndiciesToCopy_2[8] = 13; //PC_Stop_Thru_Separation_NuBar
  IndiciesToCopy_2[9] = Index_fcstopmu_bg_sub; //fcstopmu_bg_sub

  MTupleBranchName = "wgts_SKCalibWeights";
  AddWeightToMTuple(MTupleDir+MTupleFileName,MTupleTreeName,MTupleBranchName,WeightDir+WeightFileName,WeightTreeName,WeightBranchName,nWeights,IndiciesToCopy_2);

  std::vector<int> IndiciesToCopy_3(4);
  IndiciesToCopy_3[0] = 14; //dis_q2_high_W
  IndiciesToCopy_3[1] = Index_dis_had_mult; //dis_had_mult
  IndiciesToCopy_3[2] = Index_dis_q2_vec_low_W; //dis_q2_vec_low_W
  IndiciesToCopy_3[3] = Index_dis_q2_axi_low_W; //dis_q2_axi_low_W

  MTupleBranchName = "wgts_ATMPDXsecWeights";
  AddWeightToMTuple(MTupleDir+MTupleFileName,MTupleTreeName,MTupleBranchName,WeightDir+WeightFileName,WeightTreeName,WeightBranchName,nWeights,IndiciesToCopy_3);
  
}

void AddAtmpdFriendWeights(TString Period = "sk4") {
  std::vector<TString> WeightFileNames;
  std::vector<TString> MTupleFileNames;

  // The five FC files of the unified selection. Period: "sk4" or "sk5"
  for (int iFile=1;iFile<=5;iFile++) {
    WeightFileNames.push_back(Period+Form("_fcmc_tau_fQv4r0_sf_minituple_100yr_%02i_unified.sysfriend.root",iFile));
    MTupleFileNames.push_back(Period+Form("_fcmc_combined_fitQunv4r0c_20261127_unified_%i.root",iFile));
  }

  if (WeightFileNames.size() != MTupleFileNames.size()) {
    std::cerr << "Mismatch in WeightFileNames and MTupleFileNames!" << std::endl;
    throw;
  }

  for (int iFile=0;iFile<WeightFileNames.size();iFile++) {
    AddAtmpdFriendWeightsToMTuple(WeightFileNames[iFile],MTupleFileNames[iFile]);
  }
}
