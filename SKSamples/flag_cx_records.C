// Writes a copy of an MTuple file in which the records that stop T2KReWeight's pion code are marked to be skipped.
// The pion code (T2KGEANTUtils.cxx) takes every secondary record with iflgscnd == 4 as a pion charge exchange and
// stops the whole program when the outgoing particle is neither a pi0 nor the antiparticle of the incoming one.
// Such a record is not a pion interaction. In sk4 Sample18 it is a muon after a muon-nuclear interaction.
// This macro sets iflgscnd of exactly those records to 7, the value the pion code skips. Nothing else changes.
// The copy is only an input for add_info_to_mtuples or SKGenWeights. restore_flags.C puts the old values back.
// The copy holds the tree under one key. The input file is only read.
// Usage: root -l -b -q 'flag_cx_records.C("in.root","out.root")'
#include <string>
void flag_cx_records(const char* fin, const char* fout) {
  TFile* A = TFile::Open(fin, "READ");
  if (A == nullptr || A->IsZombie()) { printf("FLAG cannot open %s\nFLAG RESULT: BAD\n", fin); return; }
  TTree* t = nullptr; A->GetObject("atm_minituple", t);
  if (t == nullptr) { printf("FLAG no tree atm_minituple in %s\nFLAG RESULT: BAD\n", fin); return; }
  TLeaf* ln = t->GetLeaf("nscndprt"); TLeaf* lf = t->GetLeaf("iflgscnd"); TLeaf* lo = t->GetLeaf("iprtscnd"); TLeaf* li = t->GetLeaf("iprntprt"); TLeaf* lm = t->GetLeaf("lmecscnd");
  if (ln == nullptr || lf == nullptr || lo == nullptr || li == nullptr) { printf("FLAG a branch of the secondary records is missing\nFLAG RESULT: BAD\n"); return; }
  if (std::string(lf->GetTypeName()) == "Int_t") { } else { printf("FLAG iflgscnd has type %s, expected Int_t\nFLAG RESULT: BAD\n", lf->GetTypeName()); return; }
  TFile* B = TFile::Open(fout, "RECREATE");
  if (B == nullptr || B->IsZombie()) { printf("FLAG cannot create %s\nFLAG RESULT: BAD\n", fout); return; }
  TTree* u = t->CloneTree(0); u->SetAutoSave(0);
  Long64_t n = t->GetEntries(), nrec = 0, nev = 0;
  for (Long64_t i = 0; i < n; i++) {
    t->GetEntry(i);
    int ns = (int)ln->GetValue(); int* f = (int*)lf->GetValuePointer(); bool hit = false;
    for (int g = 0; g < ns; g++) {
      if (f[g] == 4) {
        int po = (int)lo->GetValue(g), pi = (int)li->GetValue(g);
        if (po == 111 || po == -pi) continue;
        if (nrec < 12) printf("FLAG entry %lld, record %d of %d: incoming %d, outgoing %d, mechanism %d: iflgscnd 4 set to 7\n", i, g, ns, pi, po, lm ? (int)lm->GetValue(g) : -1);
        f[g] = 7; nrec++; hit = true;
      }
    }
    if (hit) nev++;
    u->Fill();
  }
  B->cd(); u->Write("", TObject::kOverwrite);
  Long64_t nout = u->GetEntries(); int nb = u->GetNbranches(), nb0 = t->GetNbranches();
  u->ResetBranchAddresses(); B->Close(); A->Close();
  TFile C(fout); int keys = 0; if (C.IsZombie() == false) for (auto k : *C.GetListOfKeys()) keys++;
  printf("FLAG entries in %lld, out %lld; branches in %d, out %d; keys out %d; records changed: %lld in %lld events\n", n, nout, nb0, nb, keys, nrec, nev);
  printf("FLAG RESULT: %s\n", (nout == n && nb == nb0 && keys == 1) ? "OK" : "BAD");
}