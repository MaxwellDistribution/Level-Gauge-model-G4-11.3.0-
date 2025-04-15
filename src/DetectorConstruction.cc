#include <iostream>

#include "DetectorConstruction.hh"

#include "G4Material.hh"
#include "G4MaterialTable.hh"
#include "G4Element.hh"
#include "G4ElementTable.hh"
#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4Polycone.hh"
#include "G4NistManager.hh"
#include "G4LogicalVolume.hh"
#include "G4ThreeVector.hh"
#include "G4PVPlacement.hh"
#include "G4VisAttributes.hh"
#include "G4SDManager.hh"
#include "G4VSensitiveDetector.hh"
#include "G4LogicalBorderSurface.hh"
#include "G4OpticalSurface.hh"
#include "G4VisAttributes.hh"

using namespace CLHEP;

DetectorConstruction::DetectorConstruction()
{
  fDetectorMessenger = new DetectorMessenger(this);
}

DetectorConstruction::~DetectorConstruction()
{
  if (fDetectorMessenger) {
    delete fDetectorMessenger;
    fDetectorMessenger = 0;
  }
}


G4VPhysicalVolume* DetectorConstruction::Construct()
{

	//----------------------------------------------------
	// Material definitions
	//----------------------------------------------------
  std::cout << "fOilLevel == " <<  fOilLevel/m << std::endl;
  std::cout << "fFoamLevel == " <<  fFoamLevel/m << std::endl;

	G4String name, symbol;             //a=mass of a mole;
	G4double a, z, density;            //z=mean number of protons;

	G4int ncomponents, natoms;

	G4double pressure    = 3.e-18*pascal;
	G4double temperature = 2.73*kelvin;
	density     = 1.e-25*g/cm3;

	G4Material* Vacuum = new G4Material(name="Galactic", z=1., a=1.01*g/mole,
										density,kStateGas,temperature,pressure);
	G4NistManager* nist = G4NistManager::Instance();
	G4Material* Air= nist->FindOrBuildMaterial("G4_AIR");


	//
	// define simple Elements
	//

	// O
	a = 15.999*g/mole;
	G4Element* O  = new G4Element(name="Oxygen" ,symbol="O" , z= 8., a);

	// Mg
	a = 24.305*g/mole;
	G4Element* Mg  = new G4Element(name="Magnesium"  ,symbol="Mg" , z= 12., a);

	// Si
	a = 28.0855*g/mole;
	G4Element* Si  = new G4Element(name="Silicon_1"  ,symbol="Si" , z= 14., a);

	// Cl
	a = 35.453*g/mole;
	G4Element* Cl  = new G4Element(name="Chlorine"  ,symbol="Cl" , z= 17., a);

	// K
	a = 39.0983*g/mole;
	G4Element* K  = new G4Element(name="Potassium"  ,symbol="K" , z= 19., a);

	// Br
	a = 79.904*g/mole;
	G4Element* Br  = new G4Element(name="Bromine"  ,symbol="Br" , z= 35., a);

	// Sb
	a = 121.76*g/mole;
	G4Element* Sb = new G4Element(name="Antimony",symbol="Sb" , z= 51., a);

	// Cs
	a = 132.905*g/mole;
	G4Element* Cs = new G4Element(name="Cesium",symbol="Cs" , z= 55., a);

	// La
	a = 138.905*g/mole;
	G4Element* La = new G4Element(name="Lanthanum",symbol="La" , z= 57., a);

	//H
	a = 1.01*g/mole;
	G4Element* H = new G4Element(name="Hydrogen",symbol="H" , z= 1., a);
	//C
	a = 12.01*g/mole;
	G4Element* C = new G4Element(name="Carbon",symbol="C" , z= 6., a);
	//Fe
	a = 7.84*g/mole;
	G4Element* Fe = new G4Element(name="Iron",symbol="C" , z= 6., a);



	//
	// define simple materials
	//


	//Silicon for tube
	a = 28.0855*g/mole;
	density  = 2.329*g/mole;
	G4Material* Silicon = new G4Material(name="Silicon", z=14., a, density);


	// Bc_408
	density = 1.023*g/cm3;
	G4Material* Bc_408 = new G4Material(name="Bc_408", density, ncomponents=2);
	Bc_408->AddElement(H, 8.4*perCent);
	Bc_408->AddElement(C, 91.6*perCent);

	//steel
	density = 7.85*g/cm3;
    G4Material* Steel = new G4Material(name="Steel",density,ncomponents=2);
    Steel->AddElement(Fe, 98*perCent);
    Steel->AddElement(C, 2*perCent);

    //Mineral wool
	density = 0.1*g/cm3;
    G4Material* Wool = new G4Material(name="Wool",density,ncomponents=2);
    Wool->AddElement(Si, natoms=1);
    Wool->AddElement(O, natoms=2);
    //Petroleum
    density = 1.04*g/cm3;
    G4Material* Petroleum = new G4Material(name="Petroleum",density,ncomponents=2);
    Petroleum->AddElement(C, natoms=8);
    Petroleum->AddElement(H, natoms=18);

    density = 0.01*g/cm3;
    G4Material* Foam = new G4Material(name="Foam",density,ncomponents=2);
    Foam->AddElement(C, natoms=8);
    Foam->AddElement(H, natoms=18);




	//------------------------------------------------------
	// Optical properties
	//------------------------------------------------------


	const G4int num_for_si = 5;

	G4double PhotonEnergy1[num_for_si] = {2.0*eV, 3.3*eV, 4.1*eV, 4.8*eV, 7.0*eV};
	G4double SiliconRefractionIndex[num_for_si] = {3.96, 6.7, 5.02, 1.68, 1.47};
	G4double SiliconAbsorptionLength[num_for_si] = {1.0E-8*m, 1.0E-8*m, 1.0E-8*m, 1.0E-8*m, 1.0E-8*m};

	G4MaterialPropertiesTable* SiliconMPT = new G4MaterialPropertiesTable();

	SiliconMPT->AddProperty("RINDEX", PhotonEnergy1, SiliconRefractionIndex,
						   2);
	SiliconMPT->AddProperty("ABSLENGTH", PhotonEnergy1, SiliconAbsorptionLength,
						   2);

	Silicon->SetMaterialPropertiesTable(SiliconMPT);

	const G4int nEntries = 12;

	G4double PhotonEnergy[nEntries] = {2.08*eV, 2.38*eV, 2.58*eV, 2.7*eV, 2.76*eV, 2.82*eV, 2.92*eV, 2.95*eV, 3.02*eV, 3.1*eV, 3.26*eV, 3.44*eV};

	// Bc_408

	G4double Bc_408RefractionIndex[nEntries] = {1.58, 1.58, 1.58, 1.58, 1.58, 1.58, 1.58, 1.58, 1.58, 1.58,1.58, 1.58};

	G4double Bc_408AbsorptionLength[nEntries] = {380*cm, 380*cm, 380*cm, 380*cm, 380*cm, 380*cm, 380*cm, 380*cm, 380*cm, 380*cm, 380*cm, 380*cm};
	G4MaterialPropertiesTable* Bc_408MPT = new G4MaterialPropertiesTable();

	Bc_408MPT->AddProperty("RINDEX",PhotonEnergy,Bc_408RefractionIndex,
						  nEntries);
	Bc_408MPT->AddProperty("ABSLENGTH",PhotonEnergy,Bc_408AbsorptionLength,
						  nEntries);

	G4double ScintFast[nEntries] = {0,0.03,0.17,0.40,0.55,0.83,1.00,0.84,0.49,0.20,0.07,0.04};
	Bc_408MPT->AddProperty("SCINTILLATIONCOMPONENT1",PhotonEnergy,ScintFast,nEntries);
	Bc_408MPT->AddConstProperty("SCINTILLATIONYIELD",10000./MeV);
	Bc_408MPT->AddConstProperty("RESOLUTIONSCALE",1.);
	Bc_408MPT->AddConstProperty("SCINTILLATIONRISETIME1", 0.9 * ns);
	Bc_408MPT->AddConstProperty("SCINTILLATIONTIMECONSTANT1",1.*ns);
	Bc_408MPT->AddConstProperty("SCINTILLATIONYIELD1",1.);
	Bc_408MPT->AddConstProperty("SCINTILLATIONYIELD2",0.);
	Bc_408->SetMaterialPropertiesTable(Bc_408MPT);


	//Air
	G4double airRefractionIndex[nEntries] = {1.0,1.0,1.0,1.0,1.0,1.0,1.0,1.0,1.0,1.0, 1.0,1.0};
	G4double airReflectivity[nEntries] = {0. , 0. ,0. ,0. ,0. ,0. ,0. ,0. ,0. ,0. ,0.,0.};

	G4MaterialPropertiesTable* airMPT = new G4MaterialPropertiesTable();
	airMPT->AddProperty("RINDEX",PhotonEnergy,airRefractionIndex,nEntries);
	airMPT->AddProperty("REFLECTIVITY", PhotonEnergy, airReflectivity, nEntries);
	Air->SetMaterialPropertiesTable(airMPT);

	//------------------------------------------------------
	// Detector geometry
	//------------------------------------------------------

	//
	// World
	//

	G4double WorldSize= 15.*m;

	G4Box*
    solidWorld = new G4Box("World",		       	                  //its name
						   WorldSize/2,WorldSize/2,WorldSize/2);  //its size

	G4LogicalVolume*
    logicWorld = new G4LogicalVolume(solidWorld,      	//its solid
									 Air,	        //its material
									 "World");		    //its name

	G4VPhysicalVolume*
    physiWorld = new G4PVPlacement(0,			    //no rotation
								   G4ThreeVector(),	//at (0,0,0)
								   "World",		    //its name
								   logicWorld,		//its logical volume
								   NULL,		    //its mother  volume
								   false,	       	//no boolean operation
								   0);			    //copy number


	//
	// Detector
	//

	G4double ScintHalfLength =100*cm;
	G4double ScintSize = 5.*cm;




	G4double CameraThickness = 0*mm;
	G4double CameraHalfLength = 5*m;
	G4double CameraInnerRadius = 4*m;
	G4double CameraOuterRadius = 4.03*m;

	G4double SiPMHalfLength = 0.35*mm;
	G4double SiPMSize = 12*mm;
	G4double add_SiPMSize = 6*mm;
	G4double IsoThickness = 200*mm;

	G4double StartPhi = 0.*deg;
	G4double DeltaPhi = 360.*deg;

	fOilLevel = 2*m;
	fFoamLevel = 0.2*m;

	// Camera

	G4Tubs* solidCamera = new G4Tubs("Camera",CameraInnerRadius, CameraOuterRadius, CameraHalfLength,StartPhi,DeltaPhi);

	G4LogicalVolume* logicCamera = new G4LogicalVolume(solidCamera,Steel,"Camera");

	G4ThreeVector positionCamera = G4ThreeVector(0.*cm,0.*cm,0.*cm);

	G4VPhysicalVolume* physiCamera = new G4PVPlacement(0,positionCamera,
														  "Camera",logicCamera,
														  physiWorld,false,0);

	//Isolation
	G4Tubs* solidIso = new G4Tubs("Iso",CameraOuterRadius, CameraOuterRadius+IsoThickness, CameraHalfLength,StartPhi,DeltaPhi);

	G4LogicalVolume* logicIso = new G4LogicalVolume(solidIso,Wool,"Iso");

	G4ThreeVector positionIso = G4ThreeVector(0.*cm,0.*cm,0.*cm);

	G4VPhysicalVolume* physiIso = new G4PVPlacement(0,positionIso,
														  "Iso",logicIso,
														  physiWorld,false,0);


	//Crystal



	G4Box* solidCrystal = new G4Box("Crystal",
									 ScintSize/2,ScintSize/2,ScintHalfLength);

	G4LogicalVolume* logicCrystal = new G4LogicalVolume(solidCrystal,Bc_408,
														"Crystal");

	G4ThreeVector positionCrystal = G4ThreeVector(CameraOuterRadius+IsoThickness+(ScintSize)/2,0.*cm,
                                                  0);
	//G4RotationMatrix rotm  = G4RotationMatrix();
   //rotm.rotateZ(45*deg);
    //G4Transform3D transform = G4Transform3D(rotm,positionCrystal);

	G4VPhysicalVolume* physiCrystal = new G4PVPlacement(0, positionCrystal,
														"Crystal",logicCrystal,
														physiWorld,false,0);


	// SiPM

	G4Box* solidSiPM = new G4Box("SiPM",SiPMSize/2,SiPMSize/2,
										SiPMHalfLength);

	G4LogicalVolume* logicSiPM = new G4LogicalVolume(solidSiPM,
														  Silicon,"SiPM");

	G4ThreeVector positionSiPM = G4ThreeVector(CameraOuterRadius+IsoThickness+(ScintSize)/2,0.*cm,
													ScintHalfLength+SiPMHalfLength);

	G4VPhysicalVolume* physiSiPM = new G4PVPlacement(0,positionSiPM,
														  "SiPM",logicSiPM,
														  physiWorld,false,0);

	 // SiPM2

	/*G4Box* solidSiPM2 = new G4Box("SiPM2",SiPMSize/2,SiPMSize/2,
										SiPMHalfLength);

	G4LogicalVolume* logicSiPM2 = new G4LogicalVolume(solidSiPM2,
														  Silicon,"SiPM2");

	G4ThreeVector positionSiPM2 = G4ThreeVector(CameraOuterRadius+IsoThickness+(ScintSize)/2,0.*cm,
													-1*(ScintHalfLength+SiPMHalfLength));

	G4VPhysicalVolume* physiSiPM2 = new G4PVPlacement(0,positionSiPM2,
														  "SiPM2",logicSiPM2,
														  physiWorld,false,0);*/

    // SiPM additional 1

	/*G4Box* solidSiPM3 = new G4Box("SiPM3",add_SiPMSize/2,add_SiPMSize/2,
										SiPMHalfLength);

	G4LogicalVolume* logicSiPM3 = new G4LogicalVolume(solidSiPM3,
														  Silicon,"SiPM3");

	G4ThreeVector positionSiPM3 = G4ThreeVector(CameraOuterRadius+IsoThickness+(ScintSize)/2,SiPMSize/2 + add_SiPMSize/2,
													ScintHalfLength+SiPMHalfLength);

	G4VPhysicalVolume* physiSiPM3 = new G4PVPlacement(0,positionSiPM3,
														  "SiPM3",logicSiPM3,
														  physiWorld,false,0);*/

	/*G4Box* solidSiPM4 = new G4Box("SiPM4",add_SiPMSize/2,add_SiPMSize/2,
										SiPMHalfLength);

	G4LogicalVolume* logicSiPM4 = new G4LogicalVolume(solidSiPM4,
														  Silicon,"SiPM4");

	G4ThreeVector positionSiPM4 = G4ThreeVector(CameraOuterRadius+IsoThickness+(ScintSize)/2,SiPMSize/2 + add_SiPMSize/2,
													-1*(ScintHalfLength+SiPMHalfLength));

	G4VPhysicalVolume* physiSiPM4 = new G4PVPlacement(0,positionSiPM4,
														  "SiPM4",logicSiPM4,
														  physiWorld,false,0);*/

	 // SiPM additional 2

	/*G4Box* solidSiPM5 = new G4Box("SiPM5",add_SiPMSize/2,add_SiPMSize/2,
										SiPMHalfLength);

	G4LogicalVolume* logicSiPM5 = new G4LogicalVolume(solidSiPM5,
														  Silicon,"SiPM5");

	G4ThreeVector positionSiPM5 = G4ThreeVector(CameraOuterRadius+IsoThickness+(ScintSize)/2,-(SiPMSize/2 + add_SiPMSize/2),
													ScintHalfLength+SiPMHalfLength);

	G4VPhysicalVolume* physiSiPM5 = new G4PVPlacement(0,positionSiPM5,
														  "SiPM5",logicSiPM5,
														  physiWorld,false,0);*/

	/*G4Box* solidSiPM6 = new G4Box("SiPM5",add_SiPMSize/2,add_SiPMSize/2,
										SiPMHalfLength);

	G4LogicalVolume* logicSiPM6 = new G4LogicalVolume(solidSiPM6,
														  Silicon,"SiPM6");

	G4ThreeVector positionSiPM6 = G4ThreeVector(CameraOuterRadius+IsoThickness+(ScintSize)/2,-(SiPMSize/2 + add_SiPMSize/2),
													-1*(ScintHalfLength+SiPMHalfLength));

	G4VPhysicalVolume* physiSiPM6 = new G4PVPlacement(0,positionSiPM6,
														  "SiPM6",logicSiPM6,
														  physiWorld,false,0);*/

	//Petroleum
 // G4Tubs* solidOil = new G4Tubs("Oil",0,CameraInnerRadius, 2.9389*m,StartPhi,DeltaPhi);
	G4Tubs* solidOil = new G4Tubs("Oil",0,CameraInnerRadius, fOilLevel/2,StartPhi,DeltaPhi);

	G4LogicalVolume* logicOil = new G4LogicalVolume(solidOil,Petroleum,"Oil");

	G4ThreeVector positionOil = G4ThreeVector(0.*cm, 0*cm, -1*(CameraHalfLength)+fOilLevel/2);

	G4VPhysicalVolume* physiOil = new G4PVPlacement(0,positionOil,
														  "Oil",logicOil,
														  physiWorld,false,0);

	//Foam
	G4Tubs* solidFoam= new G4Tubs("Foam",0,CameraInnerRadius, fFoamLevel/2,StartPhi,DeltaPhi);

	G4LogicalVolume* logicFoam = new G4LogicalVolume(solidFoam,Foam,"Foam");

	G4ThreeVector positionFoam = G4ThreeVector(0.*cm, 0*cm, -1*(CameraHalfLength)+ fOilLevel + fFoamLevel/2);

	G4VPhysicalVolume* physiFoam = new G4PVPlacement(0,positionFoam,
														  "Foam",logicFoam,
														  physiWorld,false,0);

	// Scintillator - SIPM surface

   const G4int num = 2;

	G4OpticalSurface* OpCryPMTWinSurface =
	new G4OpticalSurface("CryPMTWinSurface");

	OpCryPMTWinSurface->SetType(dielectric_dielectric);
	OpCryPMTWinSurface->SetModel(glisur);
	OpCryPMTWinSurface->SetFinish(polished);

	G4LogicalBorderSurface* CryPMTWinSurface =
    new G4LogicalBorderSurface("CryPMTWinSurface",physiCrystal,physiSiPM,
							   OpCryPMTWinSurface);

   /* G4OpticalSurface* OpCryPMTWinSurface2 =
	new G4OpticalSurface("CryPMTWinSurface2");

	OpCryPMTWinSurface2->SetType(dielectric_dielectric);
	OpCryPMTWinSurface2->SetModel(glisur);
	OpCryPMTWinSurface2->SetFinish(polished);

	G4LogicalBorderSurface* CryPMTWinSurface2 =
    new G4LogicalBorderSurface("CryPMTWinSurface2",physiCrystal,physiSiPM2,
							   OpCryPMTWinSurface2);*/

	/*G4OpticalSurface* OpCryPMTWinSurface3 =
	new G4OpticalSurface("CryPMTWinSurface3");

	OpCryPMTWinSurface3->SetType(dielectric_dielectric);
	OpCryPMTWinSurface3->SetModel(glisur);
	OpCryPMTWinSurface3->SetFinish(polished);

	G4LogicalBorderSurface* CryPMTWinSurface3 =
    new G4LogicalBorderSurface("CryPMTWinSurface3",physiCrystal,physiSiPM3,
							   OpCryPMTWinSurface3);*/

	/*G4OpticalSurface* OpCryPMTWinSurface4 =
	new G4OpticalSurface("CryPMTWinSurface4");

	OpCryPMTWinSurface4->SetType(dielectric_dielectric);
	OpCryPMTWinSurface4->SetModel(glisur);
	OpCryPMTWinSurface4->SetFinish(polished);

	G4LogicalBorderSurface* CryPMTWinSurface4 =
    new G4LogicalBorderSurface("CryPMTWinSurface4",physiCrystal,physiSiPM4,
							   OpCryPMTWinSurface4);*/

	/*G4OpticalSurface* OpCryPMTWinSurface5 =
	new G4OpticalSurface("CryPMTWinSurface5");

	OpCryPMTWinSurface5->SetType(dielectric_dielectric);
	OpCryPMTWinSurface5->SetModel(glisur);
	OpCryPMTWinSurface5->SetFinish(polished);

	G4LogicalBorderSurface* CryPMTWinSurface5 =
    new G4LogicalBorderSurface("CryPMTWinSurface5",physiCrystal,physiSiPM5,
							   OpCryPMTWinSurface5);*/

	/*G4OpticalSurface* OpCryPMTWinSurface6 =
	new G4OpticalSurface("CryPMTWinSurface6");

	OpCryPMTWinSurface6->SetType(dielectric_dielectric);
	OpCryPMTWinSurface6->SetModel(glisur);
	OpCryPMTWinSurface6->SetFinish(polished);

	G4LogicalBorderSurface* CryPMTWinSurface6 =
    new G4LogicalBorderSurface("CryPMTWinSurface6",physiCrystal,physiSiPM6,
							   OpCryPMTWinSurface6);*/


	//Scintillator - Tyvek
	G4OpticalSurface* OpTyvekSurface =
	new G4OpticalSurface("TyvekSurface");

	OpTyvekSurface->SetType(dielectric_LUT);
	OpTyvekSurface->SetModel(LUT);
	OpTyvekSurface->SetFinish(polishedtyvekair);

	G4LogicalBorderSurface* TyvekSurface =
    new G4LogicalBorderSurface("TyvekSurface",physiCrystal,physiWorld,
							   OpTyvekSurface);

	G4OpticalSurface* OpTyvekSurface1 =
	new G4OpticalSurface("TyvekSurface1");

	OpTyvekSurface1->SetType(dielectric_LUT);
	OpTyvekSurface1->SetModel(LUT);
	OpTyvekSurface1->SetFinish(polishedtyvekair);

	G4LogicalBorderSurface* TyvekSurface1 =
    new G4LogicalBorderSurface("TyvekSurface1",physiCrystal,physiIso,
							   OpTyvekSurface1);

	//------------------------------------------------------
	// visualization attributes
	//------------------------------------------------------

	//logicWorld->SetVisAttributes(G4VisAttributes::Invisible);

	//Green color for scintillator crystal
	G4VisAttributes* Att1= new G4VisAttributes(G4Colour(0.0,1.0,0.0));
	logicCrystal->SetVisAttributes(Att1);

	//Yellow color for camera
	G4VisAttributes* Att2= new G4VisAttributes(G4Colour(1.0,1.0,0.0,0.5));
	Att2->SetForceSolid(true);
	logicCamera->SetVisAttributes(Att2);

	//Blue color for SiPM
	G4VisAttributes* Att3= new G4VisAttributes(G4Colour(0.0,0.0,1.0));
	Att3->SetForceSolid(true);
	logicSiPM->SetVisAttributes(Att3);
	//logicSiPM3->SetVisAttributes(Att3);
	//logicSiPM5->SetVisAttributes(Att3);
	//logicSiPM2->SetVisAttributes(Att3);

	//White color for the isolation
	G4VisAttributes* Att4= new G4VisAttributes(G4Colour(1.0,1.0,1.0));
	logicIso->SetVisAttributes(Att4);
	//logicSiPM3->SetVisAttributes(Att4);
	//logicSiPM4->SetVisAttributes(Att4);

	//Magenta for oil
	G4VisAttributes* Att5= new G4VisAttributes(G4Colour(1.0,0.0,1.0));
	Att5->SetForceSolid(true);
   logicOil->SetVisAttributes(Att5);

    //Light blue for foam
	G4VisAttributes* Att6= new G4VisAttributes(G4Colour(0.0,1.0,1.0));
	Att6->SetForceSolid(true);
   logicFoam->SetVisAttributes(Att6);

	//
	// always return the physical World
	//

	return physiWorld;
}


