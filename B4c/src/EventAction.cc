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
/// \file B4/B4c/src/EventAction.cc
/// \brief Implementation of the B4c::EventAction class

#include "EventAction.hh"
#include "CalorimeterSD.hh"
#include "CalorHit.hh"
#include "RunAction.hh"

#include "G4AnalysisManager.hh"
#include "G4RunManager.hh"
#include "G4Event.hh"
#include "G4SDManager.hh"
#include "G4HCofThisEvent.hh"
#include "G4UnitsTable.hh"

#include "Randomize.hh"
#include <iomanip>
#include <vector>
#include <algorithm>
#include <iomanip>

namespace B4c
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void EventAction::BeginOfEventAction(const G4Event* /*event*/)
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void EventAction::EndOfEventAction(const G4Event* event)
{
  // Get the calorimeter sensitive detector
  G4SDManager* sdManager = G4SDManager::GetSDMpointer();
  G4String sdName = "BlockSD";  // make sure this matches your detector name
  G4VSensitiveDetector* sd = sdManager->FindSensitiveDetector(sdName, false);
  if (!sd) {
    G4cerr << "No sensitive detector found with name " << sdName << G4endl;
    return;
  }

  auto calorSD = dynamic_cast<CalorimeterSD*>(sd);
  if (!calorSD) {
    G4cerr << "Sensitive detector " << sdName << " is not of type CalorimeterSD." << G4endl;
    return;
  }

  auto analysisManager = G4AnalysisManager::Instance();

  // Get grid data
  const auto& grid = calorSD->GetEdepGrid();
  const int Nx = calorSD->GetNx();
  const int Ny = calorSD->GetNy();
  const int Nz = calorSD->GetNz();

  auto eventAction = (B4::RunAction*) G4RunManager::GetRunManager()->GetUserRunAction();

  eventAction->clearVectors();
  eventAction->reserveVectors(grid.size());

  for (int i = 0; i < Nx; ++i) {
    for (int j = 0; j < Ny; ++j) {
      for (int k = 0; k < Nz; ++k) {
        int idx = i + Nx * (j + Ny * k);
        if (grid[idx] > 0.0) {
          eventAction->GetEnergyDepositsVector().push_back(grid[idx] / CLHEP::MeV); // Store in MeV
          eventAction->GetEnergyXVector().push_back(i);
          eventAction->GetEnergyYVector().push_back(j);
          eventAction->GetEnergyZVector().push_back(k);
          eventAction->GetEnergyIdxVector().push_back(idx);
        }
      }
    }
  }

  analysisManager->AddNtupleRow();

  auto eventID = event->GetEventID();
  auto printModulo = G4RunManager::GetRunManager()->GetPrintProgress();
  if ( ( printModulo > 0 ) && ( eventID % printModulo == 0 ) ) {
    G4cout << "---> End of event: " << eventID << G4endl;

  // Reset the energy grid for the next event
  calorSD->ClearGrid();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}

}