// Puts back the iflgscnd values that flag_cx_records.C changed. Every record whose iflgscnd differs from the
// original file gets the original value again. Everything else in the file is kept as it is.
// orig: the split file as it was. in: the output of add_info_to_mtuples on the flagged copy. out: the final file.
// The final file holds the tree under one key. Both inputs are only read.
// Usage: root -l -b -q 'restore_flags.C("orig.root","in.root","out.root")'
#include <string>
void restore_flags(const char* forig, const char* fin, const char* fout) {
  TFile* A = TFile::Open(forig, "READ"); TFile* I = TFile::Open(fin, "READ");
  if (A == nullptr || A->IsZombie() || I == nullptr || I->IsZombie()) { printf("REST cannot open an input file\nREST RESULT: BAD\n"); return; }
  TTree* t0 = nullptr; A->GetObject("atm_minituple", t0); TTree* t1 = nullptr; I->GetObject("atm_minituple", t1);
  if (t0 == nullptr || t1 == nullptr) { printf("REST a tree is missing\nREST RESULT: BAD\n"); return; }
  t0->SetBranchStatus("*", 0); t0->SetBranchStatus("nscndprt", 1); t0->SetBranchStatus("iflgscnd", 1);
  TLeaf* n0 = t0->GetLeaf("nscndprt"); TLeaf* f0 = t0->GetLeaf("iflgscnd"); TLeaf* n1 = t1->GetLeaf("nscndprt"); TLeaf* f1 = t1->GetLeaf("iflgscnd");
  if (n0 == nullptr || f0 == nullptr || n1 == nullptr || f1 == nullptr) { printf("REST a branch of the secondary records is missing\nREST RESULT: BAD\n"); return; }
  if (std::string(f0->GetTypeName()) == "Int_t" && std::string(f1->GetTypeName()) == "Int_t") { } else { printf("REST iflgscnd is not Int_t\nREST RESULT: BAD\n"); return; }
  Long64_t n = t1->GetEntries();
  if (t0->GetEntries() > n || t0->GetEntries() < n) { printf("REST the two files have %lld and %lld entries\nREST RESULT: BAD\n", t0->GetEntries(), n); return; }
  TFile* B = TFile::Open(fout, "RECREATE");
  if (B == nullptr || B->IsZombie()) { printf("REST cannot create %s\nREST RESULT: BAD\n", fout); return; }
  TTree* u = t1->CloneTree(0); u->SetAutoSave(0);
  Long64_t nrec = 0, nev = 0, odd = 0;
  for (Long64_t i = 0; i < n; i++) {
    t0->GetEntry(i); t1->GetEntry(i);
    int ns = (int)n1->GetValue(); bool hit = false;
    if ((int)n0->GetValue() == ns) {
      int* a = (int*)f0->GetValuePointer(); int* b = (int*)f1->GetValuePointer();
      for (int g = 0; g < ns; g++) { if (b[g] == a[g]) continue; if (b[g] == 7 && a[g] == 4) { } else odd++; b[g] = a[g]; nrec++; hit = true; }
    } else odd++;
    if (hit) nev++;
    u->Fill();
  }
  B->cd(); u->Write("", TObject::kOverwrite);
  Long64_t nout = u->GetEntries(); int nb = u->GetNbranches(), nb1 = t1->GetNbranches();
  u->ResetBranchAddresses(); B->Close(); I->Close(); A->Close();
  TFile C(fout); int keys = 0; if (C.IsZombie() == false) for (auto k : *C.GetListOfKeys()) keys++;
  printf("REST entries in %lld, out %lld; branches in %d, out %d; keys out %d; records put back: %lld in %lld events; unexpected differences: %lld\n", n, nout, nb1, nb, keys, nrec, nev, odd);
  printf("REST RESULT: %s\n", (nout == n && nb == nb1 && keys == 1 && odd == 0) ? "OK" : "BAD");
}
