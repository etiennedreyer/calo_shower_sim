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
/// \file B4/B4c/src/DetectorConstruction.cc
/// \brief Implementation of the B4c::DetectorConstruction class

#include "DetectorConstruction.hh"
#include "CalorimeterSD.hh"
#include "G4Material.hh"
#include "G4NistManager.hh"

#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4PVReplica.hh"
#include "G4GlobalMagFieldMessenger.hh"
#include "G4AutoDelete.hh"

#include "G4SDManager.hh"

#include "G4VisAttributes.hh"
#include "G4Colour.hh"

#include "G4PhysicalConstants.hh"
#include "G4SystemOfUnits.hh"

namespace B4c
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4ThreadLocal
G4GlobalMagFieldMessenger* DetectorConstruction::fMagFieldMessenger = nullptr;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* DetectorConstruction::Construct()
{
  // Define materials
  DefineMaterials();

  // Define volumes
  return DefineVolumes();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::DefineMaterials()
{
  // Lead material defined using NIST Manager
  auto nistManager = G4NistManager::Instance();
  nistManager->FindOrBuildMaterial("G4_Pb");

  // Liquid argon material
  G4double a;  // mass of a mole;
  G4double z;  // z=mean number of protons;
  G4double density;
  new G4Material("liquidArgon", z=18., a= 39.95*g/mole, density= 1.390*g/cm3);
         // The argon by NIST Manager is a gas with a different density

  // Vacuum
  new G4Material("Galactic", z=1., a=1.01*g/mole,density= universe_mean_density,
                  kStateGas, 2.73*kelvin, 3.e-18*pascal);

  // Print materials
  G4cout << *(G4Material::GetMaterialTable()) << G4endl;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* DetectorConstruction::DefineVolumes()
{
  // Geometry parameters
  G4double blockSizeXY = 10. * cm;
  G4double blockSizeZ  = 30. * cm;   // depth of material
  G4double worldSizeXY = 1.2 * blockSizeXY;
  G4double worldSizeZ  = 1.2 * blockSizeZ;

  // Get materials
  auto defaultMaterial = G4Material::GetMaterial("Galactic");
  auto detectorMaterial = G4Material::GetMaterial("G4_Pb"); // or "G4_Si", "liquidArgon", etc.

  if (!defaultMaterial || !detectorMaterial) {
    G4ExceptionDescription msg;
    msg << "Cannot retrieve materials already defined.";
    G4Exception("DetectorConstruction::DefineVolumes()", "MyCode0001",
                FatalException, msg);
  }

  // World volume
  auto worldS = new G4Box("World", worldSizeXY/2, worldSizeXY/2, worldSizeZ/2);
  auto worldLV = new G4LogicalVolume(worldS, defaultMaterial, "World");
  auto worldPV = new G4PVPlacement(nullptr, G4ThreeVector(), worldLV,
                                   "World", nullptr, false, 0, fCheckOverlaps);

  // Detector block (homogeneous material)
  auto blockS = new G4Box("Block", blockSizeXY/2, blockSizeXY/2, blockSizeZ/2);
  auto blockLV = new G4LogicalVolume(blockS, detectorMaterial, "BlockLV");

  new G4PVPlacement(nullptr, G4ThreeVector(0,0,0), blockLV,
                    "Block", worldLV, false, 0, fCheckOverlaps);

  // Visualization attributes
  worldLV->SetVisAttributes(G4VisAttributes::GetInvisible());
  auto vis = new G4VisAttributes(G4Colour(0.2,0.2,1.0));
  vis->SetForceSolid(true);
  blockLV->SetVisAttributes(vis);

  return worldPV;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::ConstructSDandField()
{
  auto sdManager = G4SDManager::GetSDMpointer();

  // Define voxel grid parameters
  G4int nx = 64, ny = 64, nz = 16;
  G4double sizeX = 10. * cm;
  G4double sizeY = 10. * cm;
  G4double sizeZ = 30. * cm;

  auto blockSD = new CalorimeterSD("BlockSD", "BlockHitsCollection",
                                   nx, ny, nz, sizeX, sizeY, sizeZ);
  sdManager->AddNewDetector(blockSD);
  SetSensitiveDetector("BlockLV", blockSD);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}
