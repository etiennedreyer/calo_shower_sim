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
/// \file B4/B4c/src/CalorimeterSD.cc
/// \brief Implementation of the B4c::CalorimeterSD class

#include "CalorimeterSD.hh"
#include "G4HCofThisEvent.hh"
#include "G4Step.hh"
#include "G4ThreeVector.hh"
#include "G4SDManager.hh"
#include "G4ios.hh"
#include "G4AnalysisManager.hh"

namespace B4c
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

CalorimeterSD::CalorimeterSD(const G4String& name,
                             const G4String& hitsCollectionName,
                             G4int nx, G4int ny, G4int nz,
                             G4double sizeX, G4double sizeY, G4double sizeZ)
 : G4VSensitiveDetector(name),
   fNx(nx), fNy(ny), fNz(nz),
   fBlockSizeX(sizeX), fBlockSizeY(sizeY), fBlockSizeZ(sizeZ)
{
  collectionName.insert(hitsCollectionName);

  fVoxelSizeX = sizeX / nx;
  fVoxelSizeY = sizeY / ny;
  fVoxelSizeZ = sizeZ / nz;
  fEdepGrid.resize(nx * ny * nz, 0.0);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void CalorimeterSD::Initialize(G4HCofThisEvent*)
{
  std::fill(fEdepGrid.begin(), fEdepGrid.end(), 0.0);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4bool CalorimeterSD::ProcessHits(G4Step* step, G4TouchableHistory*)
{
  auto edep = step->GetTotalEnergyDeposit();
  if (edep == 0.) return false;

  G4ThreeVector pos = step->GetPreStepPoint()->GetPosition();

  // Map position to voxel index
  G4double x = pos.x() + fBlockSizeX / 2.0;
  G4double y = pos.y() + fBlockSizeY / 2.0;
  G4double z = pos.z() + fBlockSizeZ / 2.0;

  int ix = int(x / fVoxelSizeX);
  int iy = int(y / fVoxelSizeY);
  int iz = int(z / fVoxelSizeZ);

  if (ix < 0 || ix >= fNx || iy < 0 || iy >= fNy || iz < 0 || iz >= fNz)
    return false;  // outside detector bounds

  int idx = ix + fNx * (iy + fNy * iz);
  fEdepGrid[idx] += edep;

  return true;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void CalorimeterSD::EndOfEvent(G4HCofThisEvent*)
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}
