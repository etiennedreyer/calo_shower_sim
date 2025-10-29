//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
//
/// \file B4/B4c/include/RunAction.hh
/// \brief Definition of the B4::RunAction class

#ifndef B4RunAction_h
#define B4RunAction_h 1

#include "G4UserRunAction.hh"
#include "globals.hh"

#include <vector>

class G4Run;

namespace B4
{

/// Run action class
///
/// It accumulates statistic and computes dispersion of the energy deposit
/// and track lengths of charged particles with use of analysis tools:
/// H1D histograms are created in BeginOfRunAction() for the following
/// physics quantities:
/// - Edep in absorber
/// - Edep in gap
/// - Track length in absorber
/// - Track length in gap
/// The same values are also saved in the ntuple.
/// The histograms and ntuple are saved in the output file in a format
/// according to a specified file extension.
///
/// In EndOfRunAction(), the accumulated statistic and computed
/// dispersion is printed.
///

class RunAction : public G4UserRunAction
{
  public:
    RunAction();
    ~RunAction() override = default;

    void BeginOfRunAction(const G4Run*) override;
    void   EndOfRunAction(const G4Run*) override;
    std::vector<G4float>& GetEnergyDepositsVector() { return fEnergyDepositsVector; }
    std::vector<G4int>& GetEnergyXVector() { return fEnergyXVector; }
    std::vector<G4int>& GetEnergyYVector() { return fEnergyYVector; }
    std::vector<G4int>& GetEnergyZVector() { return fEnergyZVector; }
    std::vector<G4int>& GetEnergyIdxVector() { return fEnergyIdxVector; }
    void clearVectors() {
      fEnergyDepositsVector.clear();
      fEnergyXVector.clear();
      fEnergyYVector.clear();
      fEnergyZVector.clear();
      fEnergyIdxVector.clear();
    }
    void reserveVectors(size_t size) {
      fEnergyDepositsVector.reserve(size);
      fEnergyXVector.reserve(size);
      fEnergyYVector.reserve(size);
      fEnergyZVector.reserve(size);
      fEnergyIdxVector.reserve(size);
    }

  private:
    std::vector<G4float> fEnergyDepositsVector;
    std::vector<G4int> fEnergyXVector;
    std::vector<G4int> fEnergyYVector;
    std::vector<G4int> fEnergyZVector;
    std::vector<G4int> fEnergyIdxVector;
};

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#endif

