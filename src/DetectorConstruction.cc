#include <iostream>

#include "DetectorConstruction.hh"

#include "G4Material.hh"
#include "G4MaterialTable.hh"
#include "G4Element.hh"
#include "G4ElementTable.hh"
#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4Cons.hh"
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
#include "G4UnionSolid.hh"
#include "G4SubtractionSolid.hh"
#include "G4ExtrudedSolid.hh"
#include "G4CutTubs.hh"
#include "DetectorMessenger.hh"

#include "CADMesh.hh"

using namespace CLHEP;

DetectorConstruction::DetectorConstruction()
{
  DetectorMessenger* fDetectorMessenger = new DetectorMessenger(this);
}

DetectorConstruction::~DetectorConstruction()
{
  if (fDetectorMessenger) 
  {
    delete fDetectorMessenger;
    fDetectorMessenger = 0;
  }
}

G4VPhysicalVolume* DetectorConstruction::Construct()
{

	//----------------------------------------------------
	// Material definitions
	//----------------------------------------------------

  	//std::cout << "fOilLevel == " <<  fOilLevel/m << std::endl;
  	//std::cout << "fFoamLevel == " <<  fFoamLevel/m << std::endl;

	G4String name, symbol;             //a=mass of a mole;
	G4double a, z, density;            //z=mean number of protons;

	G4int ncomponents, natoms;

	G4double pressure = 3.e-18*pascal;
	G4double temperature = 2.73*kelvin;
	density = 1.e-25*g/cm3;

	G4Material* Vacuum = new G4Material(name="Galactic", z=1., a=1.01*g/mole,
										density,kStateGas,temperature,pressure);
	G4NistManager* nist = G4NistManager::Instance();
	G4Material* Air= nist->FindOrBuildMaterial("G4_AIR");

	//Water parameters (are not defined for macros use)
	//G4double WaterLevel;
	//G4double WaterDensity;

	//G4cout << G4endl << "Water level detector construction cc: " << WaterLevel << G4endl;
	//G4cout << G4endl << "Water density detector construction cc: " << WaterDensity << G4endl;

	//fWaterLevel = 75*mm;
	//fWaterDensity = 1.0*g/cm3;

	//
	// define simple Elements
	//

	//O
	a = 15.999*g/mole;
	G4Element* O  = new G4Element(name="Oxygen" ,symbol="O" , z = 8., a);

	//Mg
	a = 24.305*g/mole;
	G4Element* Mg  = new G4Element(name="Magnesium"  ,symbol="Mg" , z = 12., a);

	//Na
	a = 22.9897*g/mole;
	G4Element* Na  = new G4Element(name="Sodium"  ,symbol="Na" , z = 11., a);

	//I
	a = 126.904*g/mole;
	G4Element* I  = new G4Element(name="Iodide"  ,symbol="I" , z = 53., a);

	//Si
	a = 28.0855*g/mole;
	G4Element* Si  = new G4Element(name="Silicon"  ,symbol="Si" , z = 14., a);

	//Al
	a = 26.982*g/mole;
	G4Element* Al = new G4Element(name="Aluminium", symbol="Al", z =13., a);

	//Cl
	a = 35.453*g/mole;
	G4Element* Cl  = new G4Element(name="Chlorine"  ,symbol="Cl" , z = 17., a);

	//K
	a = 39.0983*g/mole;
	G4Element* K  = new G4Element(name="Potassium"  ,symbol="K" , z = 19., a);

	//Br
	a = 79.904*g/mole;
	G4Element* Br  = new G4Element(name="Bromine"  ,symbol="Br" , z = 35., a);

	//Sb
	a = 121.76*g/mole;
	G4Element* Sb = new G4Element(name="Antimony",symbol="Sb" , z = 51., a);

	//Cs
	a = 132.905*g/mole;
	G4Element* Cs = new G4Element(name="Cesium",symbol="Cs" , z = 55., a);

	//La
	a = 138.905*g/mole;
	G4Element* La = new G4Element(name="Lanthanum",symbol="La" , z = 57., a);

	//H
	a = 1.01*g/mole;
	G4Element* H = new G4Element(name="Hydrogen",symbol="H" , z = 1., a);

	//C
	a = 12.01*g/mole;
	G4Element* C = new G4Element(name="Carbon",symbol="C" , z = 6., a);

	//Fe
	a = 55.85*g/mole;
	G4Element* Fe = new G4Element(name="Iron",symbol="C" , z = 26., a);

	//Tl
	a = 204.385*g/mole;
	G4Element* Tl = new G4Element(name="Thallium",symbol="Tl",z = 81., a);

	//B
	a = 10.821*g/mole;
	G4Element* B = new G4Element(name="Boron", symbol="B", z = 5., a);

	//Cu
	a = 63.546*g/mole;
	G4Element* Cu = new G4Element(name="Copper", symbol="Cu", z = 29., a);

	//Ca
	a = 40.078*g/mole;
	G4Element* Ca = new G4Element(name="Calcium", symbol="Ca", z = 20., a);

	//Zn
	a = 65.382*g/mole;
	G4Element* Zn = new G4Element(name="Zinc", symbol="Zn", z = 30., a);

	//Ni
	a = 58.693*g/mole;
	G4Element* Ni = new G4Element(name="Nickel", symbol="Ni", z=28., a);

	//Pb
	a = 207.211*g/mole;
	G4Element* Pb = new G4Element(name="Lead", symbol="Pb", z=82., a);

	//P
	a = 30.974*g/mole;
	G4Element* P = new G4Element(name="Phosphorus", symbol="P", z=15., a);

	//Bi
	a = 208.980*g/mole;
	G4Element* Bi = new G4Element(name="Bismuth", symbol="Bi", z=83., a);

	//F
	a = 18.998*g/mole;
	G4Element* F = new G4Element(name="Fluorine", symbol="F", z=9., a);

	//Ba
	a = 137.327*g/mole;
	G4Element* Ba = new G4Element(name="Barium", symbol="Ba", z=56., a);

	//As
	a = 74.922*g/mole;
	G4Element* As = new G4Element(name="Arsenic", symbol="As", z=33., a);

	//N
	a = 14.007*g/mole;
	G4Element* N = new G4Element(name="Nitrogen", symbol="N", z=7., a);

	//W
	a = 183.84*g/mole;
	G4Element* W = new G4Element(name="Tungsten", symbol="W", z=74., a);


	//
	// define materials
	//

	//Silicon for tube
	a = 28.0855*g/mole;
	density = 2.329*g/cm3;
	G4Material* Silicon = new G4Material(name="Silicon", z=14., a, density);

	//Aluminium
	a = 26.982*g/mole;
	density = 2.699*g/cm3;
	G4Material* Aluminium = new G4Material(name="Aluminium", z=13., a, density);

	//Copper
	a = 63.546*g/mole;
	density = 8.92*g/cm3;
	G4Material* Copper = new G4Material(name="Copper", z=29., a, density);

	//PLA plastic
	density = 1.43*g/cm3;
	G4Material* PLA = new G4Material(name="PLA", density, ncomponents=3);
	PLA->AddElement(C, natoms=3);
	PLA->AddElement(O, natoms=2);
	PLA->AddElement(H, natoms=4);

	//FR4 for curcuit plates (FR4 + epoxy resin 50/50)
	density = 1.85*g/cm3;
	G4Material* FR4 = new G4Material(name="FR4", density, ncomponents=11);
	FR4->AddElement(O, 35.5*perCent);
	FR4->AddElement(Si, 15.1*perCent);
	FR4->AddElement(Ca, 8.6*perCent);
	FR4->AddElement(Br, 7.2*perCent);
	FR4->AddElement(Al, 4.4*perCent);
	FR4->AddElement(B, 1.5*perCent);
	FR4->AddElement(N, 0.8*perCent);
	FR4->AddElement(Mg, 1.1*perCent);
	FR4->AddElement(Na, 0.4*perCent);

	FR4->AddElement(C, 23.2*perCent);
	FR4->AddElement(H, 2.2*perCent);

	//NaI(Tl)
	density = 3.67*g/cm3;
	G4Material* NaI = new G4Material(name="NaI(Tl)", density, ncomponents=3);
	NaI->AddElement(Na, 15.23*perCent);
	NaI->AddElement(I, 84.57*perCent);
	NaI->AddElement(Tl, 0.20*perCent);

	//CsI(Tl)
	density = 4.53*g/cm3;
	G4Material* CsI = new G4Material(name="CsI(Tl)", density, ncomponents=3);
	CsI->AddElement(Cs, 51.05*perCent);
	CsI->AddElement(I, 48.75*perCent);
	CsI->AddElement(Tl, 0.20*perCent);

	//Steel
	density = 7.85*g/cm3;
    G4Material* Steel = new G4Material(name="Steel",density,ncomponents=2);
    Steel->AddElement(Fe, 98*perCent);
    Steel->AddElement(C, 2*perCent);

	//Brass L63
	density = 8.50*g/cm3;
    G4Material* L63 = new G4Material(name="L63",density,ncomponents=8);
    L63->AddElement(Cu, 64.000*perCent);
    L63->AddElement(Zn, 35.413*perCent);
	L63->AddElement(Ni, 0.300*perCent);
    L63->AddElement(Fe, 0.200*perCent);
	L63->AddElement(P, 0.010*perCent);
	L63->AddElement(Pb, 0.070*perCent);
	L63->AddElement(Bi, 0.002*perCent);
	L63->AddElement(Sb, 0.005*perCent);

	//PBT plastic for connectors
	density = 1.310*g/cm3;
	G4Material* PBC = new G4Material(name="PBC",density,ncomponents=3);
	PBC->AddElement(C, natoms=12);
	PBC->AddElement(O, natoms=4);
	PBC->AddElement(H, natoms=12);

	//MgO
	density = 3.58*g/cm3;
	G4Material* MgO = new G4Material(name="MgO",density, ncomponents=2);
	MgO->AddElement(Mg, natoms=1);
	MgO->AddElement(O, natoms=1);

	//HDPE for Tyvek sheets
	density = 0.961*g/cm3;
	G4Material* HDPE = new G4Material(name="HDPE",density,ncomponents=2);
	HDPE->AddElement(C, natoms=2);
	HDPE->AddElement(H, natoms=4);

	// PTFE (Teflon) for fixator ring
	density = 2.2*g/cm3;
	G4Material* Teflon = new G4Material(name="Teflon",density,ncomponents=2);
	Teflon->AddElement(C, natoms=2);
	Teflon->AddElement(F, natoms=4);

	// K-9 glass (without lead)
	density = 2.41*g/cm3;
	G4Material* K9 = new G4Material(name="K9",density,ncomponents=7);
	K9->AddElement(Si, 23.043*perCent);
	K9->AddElement(B, 4.300*perCent);
	K9->AddElement(Ba, 1.535*perCent);
	K9->AddElement(Na, 6.933*perCent);
	K9->AddElement(K, 4.193*perCent);
	K9->AddElement(As, 0.144*perCent);
	K9->AddElement(O, 59.852*perCent);

	// Water
	density = fWaterDensity;
	G4Material* Water = new G4Material(name="Water",density,ncomponents=2);
	Water->AddElement(H, natoms=2);
	Water->AddElement(O, natoms=1);

	// TNF
	density = 17.60*g/cm3;
    G4Material* TNF = new G4Material(name="TNF",density,ncomponents=3);
    TNF->AddElement(Fe, 1.5*perCent);
    TNF->AddElement(Ni, 3.5*perCent);
	TNF->AddElement(W, 95.0*perCent);

	//PMMA
	density = 1.19*g/cm3;
	G4Material* PMMA = new G4Material(name="PMMA",density,ncomponents=3);
    PMMA->AddElement(C, natoms=5);
    PMMA->AddElement(H, natoms=8);
	PMMA->AddElement(O, natoms=2);

	//SFC
	density = 2.6*g/cm3;
	G4Material* SFC = new G4Material(name="SFC",density,ncomponents=10);
    SFC->AddElement(O, 31.51*perCent);
    SFC->AddElement(Ca, 25.31*perCent);
	SFC->AddElement(Si, 15.79*perCent);
	SFC->AddElement(C, 12.50*perCent);
	SFC->AddElement(Na, 1.50*perCent);
	SFC->AddElement(Al, 3.02*perCent);
	SFC->AddElement(K, 2.24*perCent);
	SFC->AddElement(F, 4.90*perCent);
	SFC->AddElement(Mg, 1.57*perCent);
	SFC->AddElement(Fe, 1.66*perCent);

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

	//Petroleum foam
    density = 0.01*g/cm3;
    G4Material* Foam = new G4Material(name="Foam",density,ncomponents=2);
    Foam->AddElement(C, natoms=8);
    Foam->AddElement(H, natoms=18);

	//------------------------------------------------------
	// Optical properties
	//------------------------------------------------------

	// SiPM 

	// (I have no idea why is this here genuinely, project came with this SiPM description and it is literally never used.
	// But I'm too scared to remove it even though it is completely useless and is mentioned in the code once - right here.
	// Whoever did this shit - great fucking job you muppet)

	// useless \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ useless

	const G4int num_for_si = 5;

	G4double PhotonEnergy1[num_for_si] = {2.0*eV, 3.3*eV, 4.1*eV, 4.8*eV, 7.0*eV};
	G4double SiliconRefractionIndex[num_for_si] = {3.96, 6.7, 5.02, 1.68, 1.47};
	G4double SiliconAbsorptionLength[num_for_si] = {1.0E-8*m, 1.0E-8*m, 1.0E-8*m, 1.0E-8*m, 1.0E-8*m};
	//G4double SiPMEfficiency[num_for_si] = {0.5, 0.5, 0.5, 0.5, 0.5};

	G4MaterialPropertiesTable* SiliconMPT = new G4MaterialPropertiesTable();

	SiliconMPT->AddProperty("RINDEX", PhotonEnergy1, SiliconRefractionIndex, num_for_si);
	SiliconMPT->AddProperty("ABSLENGTH", PhotonEnergy1, SiliconAbsorptionLength, num_for_si);
	//SiliconMPT->AddProperty("EFFICIENCY", PhotonEnergy1, SiPMEfficiency, num_for_si);

	Silicon->SetMaterialPropertiesTable(SiliconMPT);

	// useless ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ useless


	// Entries for optical materials

	const G4int nEntries = 16; // This count is not only for scintillator, don't remove this

	// Photon energies for optical materials

	// In nanometers: {800, 750, 700, 650, 600, 550, 500, 475, 
	//						440, 415, 390, 375, 355, 345, 325, 310}

	std::vector<G4double> PhotonEnergy = {1.54*eV, 1.65*eV, 1.77*eV, 1.91*eV, 2.07*eV, 2.25*eV, 2.48*eV, 2.61*eV, 
											2.82*eV, 2.99*eV, 3.18*eV, 3.31*eV, 3.49*eV, 3.59*eV, 3.81*eV, 4.00*eV};


	// CsI(Tl)

	std::vector<G4double> CsIRefractionIndex = {1.79, 1.79, 1.79, 1.79, 1.79, 1.79, 1.79, 1.79, 
													1.79, 1.79, 1.79, 1.79, 1.79, 1.79, 1.79, 1.79};

	std::vector<G4double> CsIAbsorptionLength = {50*cm, 50*cm, 50*cm, 50*cm, 50*cm, 50*cm, 50*cm, 50*cm, 
													50*cm, 50*cm, 50*cm, 50*cm, 50*cm, 50*cm, 50*cm, 50*cm};

	//std::vector<G4double> PhotonEnergy = {1.54*eV, 1.65*eV, 1.77*eV, 1.91*eV, 2.07*eV, 2.25*eV, 2.48*eV, 2.61*eV, 
	//											2.82*eV, 2.99*eV, 3.18*eV, 3.31*eV, 3.49*eV, 3.59*eV, 3.81*eV, 4.00*eV};

	std::vector<G4double> ScintFastCsI = {1.0, 1.6, 2.8, 5.0, 7.2, 8.2, 6.5, 4.6, 
											2.7, 1.9, 1.7, 1.0, 0.4, 0.2, 0.0, 0.0};

	G4MaterialPropertiesTable* CsIMPT = new G4MaterialPropertiesTable();

	CsIMPT->AddProperty("RINDEX", PhotonEnergy, CsIRefractionIndex, nEntries);
	CsIMPT->AddProperty("ABSLENGTH", PhotonEnergy, CsIAbsorptionLength, nEntries);
	CsIMPT->AddProperty("SCINTILLATIONCOMPONENT1", PhotonEnergy, ScintFastCsI, nEntries);
	CsIMPT->AddConstProperty("SCINTILLATIONYIELD",56000./MeV);
	CsIMPT->AddConstProperty("RESOLUTIONSCALE",1.0);
	CsIMPT->AddConstProperty("SCINTILLATIONRISETIME1", 0.9 * ns);
	CsIMPT->AddConstProperty("SCINTILLATIONTIMECONSTANT1",1020.*ns);
	CsIMPT->AddConstProperty("SCINTILLATIONYIELD1",1.);
	CsI->SetMaterialPropertiesTable(CsIMPT);

	// NaI(Tl)

	std::vector<G4double> NaIRefractionIndex = {1.85, 1.85, 1.85, 1.85, 1.85, 1.85, 1.85, 1.85, 
													1.85, 1.85, 1.85, 1.85, 1.85, 1.85, 1.85, 1.85};

	std::vector<G4double> NaIAbsorptionLength = {30*cm, 30*cm, 30*cm, 30*cm, 30*cm, 30*cm, 30*cm, 30*cm, 
													30*cm, 30*cm, 30*cm, 30*cm, 30*cm, 30*cm, 30*cm, 30*cm};

	//std::vector<G4double> PhotonEnergy = {1.54*eV, 1.65*eV, 1.77*eV, 1.91*eV, 2.07*eV, 2.25*eV, 2.48*eV, 2.61*eV, 
	//											2.82*eV, 2.99*eV, 3.18*eV, 3.31*eV, 3.49*eV, 3.59*eV, 3.81*eV, 4.00*eV};

	std::vector<G4double> ScintFastNaI = {0.0, 0.0, 0.0, 0.0, 0.010, 0.025, 0.125, 0.300, 
											0.813, 1.000, 0.875, 0.688, 0.500, 0.375, 0.050, 0.0};

	G4MaterialPropertiesTable* NaIMPT = new G4MaterialPropertiesTable();

	NaIMPT->AddProperty("RINDEX", PhotonEnergy, NaIRefractionIndex, nEntries);
	NaIMPT->AddProperty("ABSLENGTH", PhotonEnergy, NaIAbsorptionLength, nEntries);
	NaIMPT->AddProperty("SCINTILLATIONCOMPONENT1", PhotonEnergy, ScintFastNaI, nEntries);
	NaIMPT->AddConstProperty("SCINTILLATIONYIELD",38000./MeV);
	NaIMPT->AddConstProperty("RESOLUTIONSCALE",1.0);
	NaIMPT->AddConstProperty("SCINTILLATIONRISETIME1", 0.9 * ns);
	NaIMPT->AddConstProperty("SCINTILLATIONTIMECONSTANT1",250.*ns);
	NaIMPT->AddConstProperty("SCINTILLATIONYIELD1",1.);
	NaI->SetMaterialPropertiesTable(NaIMPT);

	// Air
	
	std::vector<G4double> airRefractionIndex = {1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0};
	std::vector<G4double> airReflectivity = {0. ,0. ,0. ,0. ,0. ,0. ,0. ,0. ,0. ,0. ,0. ,0. ,0. ,0. ,0. ,0.};

	G4MaterialPropertiesTable* airMPT = new G4MaterialPropertiesTable();
	airMPT->AddProperty("RINDEX", PhotonEnergy, airRefractionIndex, nEntries);
	airMPT->AddProperty("REFLECTIVITY", PhotonEnergy, airReflectivity, nEntries);
	Air->SetMaterialPropertiesTable(airMPT);

	// K-9 glass

	std::vector<G4double> K9RefractionIndex = {1.510, 1.511, 1.512, 1.514, 1.515, 1.518, 1.521, 1.523, 
													1.526, 1.529, 1.532, 1.534, 1.538, 1.540, 1.545, 1.550};

	std::vector<G4double> K9AbsorptionLength = {250*cm, 250*cm, 250*cm, 250*cm, 250*cm, 250*cm, 250*cm, 250*cm, 
													250*cm, 250*cm, 250*cm, 250*cm, 250*cm, 250*cm, 250*cm, 250*cm};

	G4MaterialPropertiesTable* K9MPT = new G4MaterialPropertiesTable();
	K9MPT->AddProperty("RINDEX", PhotonEnergy, K9RefractionIndex, nEntries);
	K9MPT->AddProperty("ABSLENGTH", PhotonEnergy, K9AbsorptionLength, nEntries);
	K9->SetMaterialPropertiesTable(K9MPT);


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
	// Iterators
	//

	G4int i = 0;
	G4int k = 0;

	//
	// Rotation matrixes
	//
	
	auto rotY90 = new G4RotationMatrix();
	rotY90->rotateY(90*deg);
	
	auto rotY270 = new G4RotationMatrix();
	rotY270->rotateY(-90*deg);

	auto rotZ90 = new G4RotationMatrix();
	rotZ90->rotateZ(90*deg);

	auto rotZ270 = new G4RotationMatrix();
	rotZ270->rotateZ(-90*deg);

	auto rotX90 = new G4RotationMatrix();
	rotX90->rotateX(90*deg);

	auto rotX270 = new G4RotationMatrix();
	rotX270->rotateX(-90*deg);

	auto rotZero = new G4RotationMatrix();
	rotZero->rotateY(0);

	//
	// Translation vectors
	//

	G4ThreeVector translation;

	//
	// Polygon side consts
	//

	const G4int HexagonSides = 6;
	const G4int PentagonSides = 5;
	const G4int SquareSides = 4;
	const G4int TriangleSides = 3;

	//
	// Detector
	//

	//Temp detector height
	G4double height = 3*m;

	//Scintillator crystal
	G4double ScintHalfLength =22.5*mm;
	G4double ScintRadius = 22.5*mm;

	//Scintillator crystal box
	G4double ScintBoxWallLength = 53.0*mm;
	G4double ScintBoxWallThickness = 2.0*mm;
	G4double ScintBoxOuterRadius = 25.5*mm;
	G4double ScintBoxBottomThickness = 1.0*mm;
	G4double ReflectorThickness = 1.0*mm;
	G4double ReflectorSideLength = 42.0*mm;
	G4double ModelGlassThickness = 7.2*mm;
	G4double GlassCoverThickness = 0.016*mm;

	G4double tempScintBoxSeparation = 2*mm;

	//Detector tube
	G4double DetectorRadius = 32.5*mm;
	G4double DetectorWallLength = 300*mm;
	G4double DetectorSideThickness = 1.5*mm;
	G4double DetectorFaceThickness = 2*mm;
	G4double DetectorBackThickness = 2*mm;
	G4double DetectorElevation = 299.47*mm;

	//Stand parameters
	G4double SidesSeparation = 130*mm;
	G4double DetectorSourceSeparation = 240*mm;
	G4double DetectorSeparation = 100*mm;
	G4double DetectorSideTranslation = -75*mm;
	G4double MeltImitatorThickness = 114.6*mm;
	G4double MeltImitatorLength = 500*mm;
	G4double MeltImitatorHeight = 800*mm;
	G4double FaceCopperThickness = 5*mm;
	G4double SecondaryCopperThicknessDetector = 6.7*mm;
	G4double SecondaryCopperThicknessSource = 6.7*mm;
	G4double WaterImitatorThicknessDetector = 4.0*mm;
	G4double WaterImitatorThicknessSource = 4.0*mm;
	G4double BackSteelThicknessDetector = 10.1*mm;
	G4double BackSteelThicknessSource = 10.1*mm;
	G4double SideImitatorPanelLength = 499*mm;
	//G4double SFCLevel = 108*mm;
	G4double SFCLevel = 108*mm;

	//0mm - max, 600mm - min
	G4double MeltImitatorExtension = fMeltLevel;

	//Pipe
	G4double PipeHalfLength = 5.0*m;
	G4double PipeInnerRadius = 75.0*mm;
	G4double PipeOuterRadius = 80.0*mm;

	//SiPM
	G4double SiPMLength = 0.7*mm;
	G4double SiPMSize = 6.0*mm;
	G4double add_SiPMSize = 6.0*mm;

	//Big circuit plate
	G4double CircuitPlateRadius = 27.5*mm;
	G4double CircuitPlateThickness = 1.6*mm;

	//Small circuit plate
	G4double CircuitPlateSmallRadius = 17.0*mm;
	G4double CircuitPlateSmallThickness = 0.8*mm;

	G4double StartPhi = 0.0*deg;
	G4double DeltaPhi = 360.0*deg;

	//Debug length
	G4double DebugLength = 2.0*m;

	//G4double IsoThickness = 200*mm;
	//fOilLevel = 2*m;
	//fFoamLevel = 0.2*m;

	//#######################################################
	//Scintillator box
	//#######################################################

	// Crystal

	G4Tubs* solidCrystal = new G4Tubs("Crystal",
									 0,ScintRadius,ScintHalfLength,StartPhi,DeltaPhi);

	// Change crystal to CsI for normal measurings
	G4LogicalVolume* logicCrystal = new G4LogicalVolume(solidCrystal,CsI,
														"Crystal");

	G4ThreeVector positionCrystal = G4ThreeVector(DetectorSideTranslation,DetectorElevation,(ScintHalfLength+ScintBoxBottomThickness+ReflectorThickness)+
															DetectorFaceThickness+tempScintBoxSeparation+DetectorSeparation);


	G4VPhysicalVolume* physiCrystal = new G4PVPlacement(0, positionCrystal,
														"Crystal",logicCrystal,physiWorld,false,0);

	// Crystal box wall

	G4Tubs* solidBoxWall1 = new G4Tubs("BoxWall1",ScintBoxOuterRadius-ScintBoxWallThickness,
														ScintBoxOuterRadius,ScintBoxWallLength/2,StartPhi,DeltaPhi);

	G4Cons* solidBoxWall2 = new G4Cons("BoxWall2", ScintBoxOuterRadius-ScintBoxWallThickness, ScintBoxOuterRadius-ScintBoxWallThickness+0.1*mm, 
														ScintBoxOuterRadius-ScintBoxWallThickness-2.4*mm, ScintBoxOuterRadius-ScintBoxWallThickness+0.1*mm, 
														2.4/2*mm, StartPhi,DeltaPhi);

	translation.set(0, 0, -2.4/2*mm + ScintBoxWallLength/2);

	G4UnionSolid* unionBoxWall = new G4UnionSolid("BoxWallAdd", solidBoxWall1, solidBoxWall2, 
															rotZero, translation);

	G4LogicalVolume* logicBoxWall = new G4LogicalVolume(unionBoxWall,Aluminium,
														"Box wall");

	G4ThreeVector positionBoxWall = G4ThreeVector(DetectorSideTranslation,DetectorElevation,(ScintBoxWallLength/2+ScintBoxBottomThickness)+
																		DetectorFaceThickness+tempScintBoxSeparation+DetectorSeparation);

	G4VPhysicalVolume* physiBoxWall = new G4PVPlacement(0, positionBoxWall,
														"Box wall",logicBoxWall,physiWorld,false,0);

	// Crystal box bottom
	
	G4Tubs* solidBoxBottom = new G4Tubs("Box bottom",
									 0,ScintBoxOuterRadius,ScintBoxBottomThickness/2,StartPhi,DeltaPhi);

	G4LogicalVolume* logicBoxBottom = new G4LogicalVolume(solidBoxBottom,Aluminium,
														"Box bottom");

	G4ThreeVector positionBoxBottom = G4ThreeVector(DetectorSideTranslation,DetectorElevation,(ScintBoxBottomThickness/2)+
																		DetectorFaceThickness+tempScintBoxSeparation+DetectorSeparation);


	G4VPhysicalVolume* physiBoxBottom = new G4PVPlacement(0, positionBoxBottom,
														"Box bottom",logicBoxBottom,physiWorld,false,0);

	// MgO reflector side

	G4Tubs* solidReflectorWall = new G4Tubs("ReflectorWall",ScintBoxOuterRadius-ScintBoxWallThickness-ReflectorThickness,
														ScintBoxOuterRadius-ScintBoxWallThickness,ReflectorSideLength/2,StartPhi,DeltaPhi);

	G4LogicalVolume* logicReflectorWall = new G4LogicalVolume(solidReflectorWall,MgO,
														"ReflectorWall");

	G4ThreeVector positionReflectorWall = G4ThreeVector(DetectorSideTranslation,DetectorElevation,(ReflectorSideLength/2+ScintBoxBottomThickness+ReflectorThickness)+
																		DetectorFaceThickness+tempScintBoxSeparation+DetectorSeparation);


	G4VPhysicalVolume* physiReflectorWall = new G4PVPlacement(0, positionReflectorWall,
														"ReflectorWall",logicReflectorWall,physiWorld,false,0);

	// MgO reflector bottom

	G4Tubs* solidReflectorBottom = new G4Tubs("ReflectorBottom",0,
														ScintBoxOuterRadius-ScintBoxWallThickness,ReflectorThickness/2,StartPhi,DeltaPhi);

	G4LogicalVolume* logicReflectorBottom = new G4LogicalVolume(solidReflectorBottom,MgO,
														"ReflectorBottom");

	G4ThreeVector positionReflectorBottom = G4ThreeVector(DetectorSideTranslation,DetectorElevation,(ReflectorThickness/2+ScintBoxBottomThickness)+
																		DetectorFaceThickness+tempScintBoxSeparation+DetectorSeparation);


	G4VPhysicalVolume* physiReflectorBottom = new G4PVPlacement(0, positionReflectorBottom,
														"ReflectorBottom",logicReflectorBottom,physiWorld,false,0);

	// PTFE (PTFE == Teflon yeeee I don't need to make a user surface for that) fixator ring (boolean body addition (works))

	G4Tubs* solidFixatorRing1 = new G4Tubs("FixatorRing1", ScintBoxOuterRadius-ScintBoxWallThickness-ReflectorThickness, 
														ScintBoxOuterRadius-ScintBoxWallThickness, 3.0/2*mm, StartPhi,DeltaPhi);

	G4Tubs* solidFixatorRing2 = new G4Tubs("FixatorRing2", ScintBoxOuterRadius-ScintBoxWallThickness-1.9*mm + (tan(pi/6)*1.9)*mm, 
														ScintBoxOuterRadius-ScintBoxWallThickness, 2.0/2*mm, StartPhi,DeltaPhi);

	G4Cons* solidFixatorRing3 = new G4Cons("FixatorRing3", ScintBoxOuterRadius-ScintBoxWallThickness-1.9*mm, 
														ScintBoxOuterRadius-ScintBoxWallThickness-1.9*mm + (tan(pi/6)*1.9)*mm,
														ScintBoxOuterRadius-ScintBoxWallThickness-1.9*mm + (tan(pi/6)*1.9)*mm, 
														ScintBoxOuterRadius-ScintBoxWallThickness-1.9*mm + (tan(pi/6)*1.9)*mm, 
														1.9/2*mm, StartPhi,DeltaPhi);

	G4Tubs* solidFixatorRing4 = new G4Tubs("FixatorRing4", ScintBoxOuterRadius-ScintBoxWallThickness-1.9*mm, 
														ScintBoxOuterRadius-ScintBoxWallThickness-1.9*mm + (tan(pi/6)*1.9)*mm+0.1*mm, 
														0.1/2*mm, StartPhi,DeltaPhi);

	translation.set(0, 0, ((2.0/2)+1.5)*mm);

	G4UnionSolid* unionFixatorRing1 = new G4UnionSolid("FixatorRingAdd1", solidFixatorRing1, solidFixatorRing2, 
															rotZero, translation);

	translation.set(0, 0, ((-1.9/2)+1.5+2.0)*mm);

	G4UnionSolid* unionFixatorRing2 = new G4UnionSolid("FixatorRingAdd2", unionFixatorRing1, solidFixatorRing3, 
															rotZero, translation);

	translation.set(0, 0, ((-0.1/2)+1.5+0.1)*mm);

	G4UnionSolid* unionFixatorRing3 = new G4UnionSolid("FixatorRingAdd3", unionFixatorRing2, solidFixatorRing4, 
															rotZero, translation);

	G4LogicalVolume* logicFixatorRing = new G4LogicalVolume(unionFixatorRing3,Teflon,
														"Fixator ring");

	G4ThreeVector positionFixatorRing = G4ThreeVector(DetectorSideTranslation,DetectorElevation,(1.5*mm+ScintBoxBottomThickness+ReflectorThickness+ReflectorSideLength)+
																		DetectorFaceThickness+tempScintBoxSeparation+DetectorSeparation);

	G4VPhysicalVolume* physiFixatorRing = new G4PVPlacement(0, positionFixatorRing,
														"Fixator ring",logicFixatorRing,physiWorld,false,0);

	// Scintillator glass window (another optical material, I'm going to throw myself out of the window)

	G4Tubs* solidGlass1 = new G4Tubs("Glass1", 0, ScintBoxOuterRadius-ScintBoxWallThickness-1.9*mm, 0.1/2*mm, StartPhi,DeltaPhi);

	G4Cons* solidGlass2 = new G4Cons("Glass2", 0, ScintBoxOuterRadius-ScintBoxWallThickness-1.9*mm, 0, 
														ScintBoxOuterRadius-ScintBoxWallThickness-1.9*mm + (tan(pi/6)*1.9)*mm, 1.9/2*mm, StartPhi,DeltaPhi);

	G4Tubs* solidGlass3 = new G4Tubs("Glass3", 0, ScintBoxOuterRadius-ScintBoxWallThickness, 2.6/2*mm, StartPhi,DeltaPhi);

	G4Cons* solidGlass4 = new G4Cons("Glass4", 0, ScintBoxOuterRadius-ScintBoxWallThickness, 0, 
														ScintBoxOuterRadius-ScintBoxWallThickness-2.6*mm, 2.6/2*mm, StartPhi,DeltaPhi);

	translation.set(0, 0, (1.9/2 + 0.1/2)*mm);	

	G4UnionSolid* unionGlass1 = new G4UnionSolid("GlassAdd1", solidGlass1, solidGlass2, 
															rotZero, translation);

	translation.set(0, 0, (2.6/2 + 0.1/2 + 1.9)*mm);	

	G4UnionSolid* unionGlass2 = new G4UnionSolid("GlassAdd2", unionGlass1, solidGlass3, 
															rotZero, translation);

	translation.set(0, 0, (2.6/2 + 0.1/2 + 1.9 + 2.6)*mm);	

	G4UnionSolid* unionGlass3 = new G4UnionSolid("GlassAdd2", unionGlass2, solidGlass4, 
															rotZero, translation);

	G4LogicalVolume* logicGlass = new G4LogicalVolume(unionGlass3,K9,
														"Glass");

	G4ThreeVector positionGlass = G4ThreeVector(DetectorSideTranslation,DetectorElevation,(0.1/2*mm+ScintBoxBottomThickness+ReflectorThickness+ScintHalfLength*2)+
																		DetectorFaceThickness+tempScintBoxSeparation+DetectorSeparation);

	G4VPhysicalVolume* physiGlass = new G4PVPlacement(0, positionGlass,
														"Glass",logicGlass,physiWorld,false,0);

	// Tyvek window cover // ADD THAT AND CHECK IF NAVIGATION PROBLEMS STILL PERSISTS // A WEEK LATER - NO IT DOES NOT, MATERIAL FIXED IT

	G4int numberSiPMx = 2;
	G4int numberSiPMy = 2;

	G4Cons* solidCover1 = new G4Cons("Cover1", ScintBoxOuterRadius-ScintBoxWallThickness-2.4*mm, 
														ScintBoxOuterRadius-ScintBoxWallThickness-2.4*mm+GlassCoverThickness*sqrt(2.0), 
														ScintBoxOuterRadius-ScintBoxWallThickness-2.4*mm-(0.2*mm+GlassCoverThickness), 
														ScintBoxOuterRadius-ScintBoxWallThickness-2.4*mm+GlassCoverThickness*sqrt(2.0)- 
														(0.2*mm+GlassCoverThickness),
														(0.2*mm+GlassCoverThickness)/2, StartPhi,DeltaPhi);

	G4Tubs* solidCover2 = new G4Tubs("Cover2", 0, ScintBoxOuterRadius-ScintBoxWallThickness-2.6*mm, GlassCoverThickness/2, StartPhi,DeltaPhi);

	// Edit when changing number of SiPMs. 
	// CoverX is for cutout alonx x-axis, CoverY is for additional cutout along y-axis if the cutout has to be a cross.

	/// For normal cutout
	G4Box* solidCover3 = new G4Box("CoverX", numberSiPMx*SiPMSize/2*mm + (numberSiPMx*0.5 - 0.5)/2*mm + 0.1*mm,
														numberSiPMy*SiPMSize/2*mm + (numberSiPMy*0.5 - 0.5)/2*mm + 0.1*mm, 10*mm);
	///

	/// Add for cross cutout
	/*G4Box* solidCover4 = new G4Box("CoverY", numberSiPMy*SiPMSize/2*mm + (numberSiPMy*0.5 - 0.5)/2*mm + 0.1*mm,
														numberSiPMx*SiPMSize/2*mm + (numberSiPMx*0.5 - 0.5)/2*mm + 0.1*mm, 10*mm);*/
	///

	/// For no spacing
	//G4Box* solidCover4 = new G4Box("CoverXSolid", numberSiPMy*SiPMSize/2*mm+0.00005*mm, numberSiPMx*SiPMSize/2*mm+0.00005*mm, 10*mm);
	///

	translation.set(0, 0, -GlassCoverThickness/2 + (0.2*mm+GlassCoverThickness)/2);	

	G4UnionSolid* unionCover1 = new G4UnionSolid("CoverAdd1", solidCover1, solidCover2, rotZero, translation);

	/// For normal rectangle cutout
	translation.set(0, 0, 0);	

	G4SubtractionSolid* subtractionCover1 = new G4SubtractionSolid("CoverSub1", unionCover1, solidCover3, rotZero, translation);
	///

	/// Add for cross cutout
	/*translation.set(0, 0, 0);

	G4SubtractionSolid* subtractionCover2 = new G4SubtractionSolid("CoverSub2", subtractionCover1, solidCover4, rotZero, translation);*/
	///

	/// For no spacing
	/*translation.set(0, 0, 0);

	G4SubtractionSolid* subtractionCover1 = new G4SubtractionSolid("CoverSub1", unionCover1, solidCover4, rotZero, translation);*/
	///

	// Change subCover 1 to subCover 2 when cross is needed (and the opposite of course)
	G4LogicalVolume* logicCover = new G4LogicalVolume(subtractionCover1,HDPE,
														"Glass cover");

	//G4ThreeVector positionCover = G4ThreeVector(0,height,-(0.2*mm+GlassCoverThickness)/2+GlassCoverThickness+PipeOuterRadius+DetectorSeparation+2.0*mm+12.5*mm+
	//													ScintBoxBottomThickness+ReflectorThickness+ScintHalfLength*2+ModelGlassThickness);

	G4ThreeVector positionCover = G4ThreeVector(DetectorSideTranslation,DetectorElevation,(0.2*mm+ScintBoxBottomThickness+ScintBoxWallLength)+
																		DetectorFaceThickness+tempScintBoxSeparation+DetectorSeparation);

	G4VPhysicalVolume* physiCover = new G4PVPlacement(0, positionCover,
														"Glass cover",logicCover,physiWorld,false,0);

	//SiPM1

	G4Box* solidSiPM1 = new G4Box("SiPM1",SiPMSize/2,SiPMSize/2,
									SiPMLength/2);

	G4LogicalVolume* logicSiPM1 = new G4LogicalVolume(solidSiPM1,Silicon,"SiPM1");

	G4ThreeVector positionSiPM1 = G4ThreeVector(3.25*mm+DetectorSideTranslation,3.25*mm+DetectorElevation,(SiPMLength/2+ScintBoxBottomThickness+
																		ReflectorThickness+ScintHalfLength*2+ModelGlassThickness)+
																		DetectorFaceThickness+tempScintBoxSeparation+DetectorSeparation);

	G4VPhysicalVolume* physiSiPM1 = new G4PVPlacement(0,positionSiPM1, "SiPM1", 
														logicSiPM1, physiWorld, false, 0);

	// SiPM2

	G4Box* solidSiPM2 = new G4Box("SiPM2",SiPMSize/2,SiPMSize/2,
										SiPMLength/2);

	G4LogicalVolume* logicSiPM2 = new G4LogicalVolume(solidSiPM2,Silicon,"SiPM2");

	G4ThreeVector positionSiPM2 = G4ThreeVector(3.25*mm+DetectorSideTranslation,-3.25*mm+DetectorElevation,(SiPMLength/2+ScintBoxBottomThickness+
																		ReflectorThickness+ScintHalfLength*2+ModelGlassThickness)+
																		DetectorFaceThickness+tempScintBoxSeparation+DetectorSeparation);

	G4VPhysicalVolume* physiSiPM2 = new G4PVPlacement(0,positionSiPM2,
														  "SiPM2",logicSiPM2,
														  physiWorld,false,0);

    // SiPM 3

	G4Box* solidSiPM3 = new G4Box("SiPM3",add_SiPMSize/2,add_SiPMSize/2,
										SiPMLength/2);

	G4LogicalVolume* logicSiPM3 = new G4LogicalVolume(solidSiPM3,Silicon,"SiPM3");

	G4ThreeVector positionSiPM3 = G4ThreeVector(-3.25*mm+DetectorSideTranslation,3.25*mm+DetectorElevation,(SiPMLength/2+ScintBoxBottomThickness+
																		ReflectorThickness+ScintHalfLength*2+ModelGlassThickness)+
																		DetectorFaceThickness+tempScintBoxSeparation+DetectorSeparation);

	G4VPhysicalVolume* physiSiPM3 = new G4PVPlacement(0,positionSiPM3,
														  "SiPM3",logicSiPM3,
														  physiWorld,false,0);

	// SiPM 4

	G4Box* solidSiPM4 = new G4Box("SiPM4",add_SiPMSize/2,add_SiPMSize/2,
										SiPMLength/2);

	G4LogicalVolume* logicSiPM4 = new G4LogicalVolume(solidSiPM4,Silicon,"SiPM4");

	G4ThreeVector positionSiPM4 = G4ThreeVector(-3.25*mm+DetectorSideTranslation,-3.25*mm+DetectorElevation,(SiPMLength/2+ScintBoxBottomThickness+
																		ReflectorThickness+ScintHalfLength*2+ModelGlassThickness)+
																		DetectorFaceThickness+tempScintBoxSeparation+DetectorSeparation);

	G4VPhysicalVolume* physiSiPM4 = new G4PVPlacement(0,positionSiPM4,
														  "SiPM4",logicSiPM4,
														  physiWorld,false,0);

	//const G4int num = 2;

	// Universal silicon surface properties

	G4MaterialPropertiesTable *OpPMTSurfaceProperty = new G4MaterialPropertiesTable();

	//std::vector<G4double> PhotonEnergy = {1.54*eV, 1.65*eV, 1.77*eV, 1.91*eV, 2.07*eV, 2.25*eV, 2.48*eV, 2.61*eV, 
	//											2.82*eV, 2.99*eV, 3.18*eV, 3.31*eV, 3.49*eV, 3.59*eV, 3.81*eV, 4.00*eV};

	// If the reflectivity is not accounted for in PDE of SiPM
	//std::vector<G4double> SiPMReflectivity = {0.32 ,0.34 ,0.37 ,0.39 ,0.41 ,0.43 ,0.46 ,0.48 ,0.53 ,0.51 ,0.51 ,0.55};
	
	// If the reflectivity is accounted for in PDE of SiPM (I think it's the case here)
	std::vector<G4double> SiPMReflectivity = {0., 0., 0., 0., 0., 0., 0., 0.,
												0., 0., 0., 0., 0., 0., 0., 0.};

	// Detection efficiency
	std::vector<G4double> SiPMEfficiency = {0.040, 0.060, 0.080, 0.125, 0.160, 0.225, 0.310, 0.350, 
												0.400, 0.400, 0.380, 0.325, 0.295, 0.280, 0.150, 0.050};

	OpPMTSurfaceProperty -> AddProperty("REFLECTIVITY", PhotonEnergy, SiPMReflectivity, nEntries);
	OpPMTSurfaceProperty -> AddProperty("EFFICIENCY", PhotonEnergy, SiPMEfficiency, nEntries);

	///

	// Scintillator - SIPM surface

	G4OpticalSurface* OpPMTSurface1 =
	new G4OpticalSurface("CryPMTWinSurface1");

	OpPMTSurface1->SetType(dielectric_metal);
	OpPMTSurface1->SetModel(unified);
	OpPMTSurface1->SetFinish(polished);

	OpPMTSurface1->SetMaterialPropertiesTable(OpPMTSurfaceProperty);

	G4LogicalBorderSurface* PMTSurface1 =
    new G4LogicalBorderSurface("CryPMTWinSurface1",physiGlass,physiSiPM1,
							   OpPMTSurface1);

	G4OpticalSurface* OpPMTSurface2 =
	new G4OpticalSurface("CryPMTWinSurface2");

	OpPMTSurface2->SetType(dielectric_metal);
	OpPMTSurface2->SetModel(unified);
	OpPMTSurface2->SetFinish(polished);

	OpPMTSurface2->SetMaterialPropertiesTable(OpPMTSurfaceProperty);

	G4LogicalBorderSurface* PMTSurface2 =
    new G4LogicalBorderSurface("CryPMTWinSurface2",physiGlass,physiSiPM2,
							   OpPMTSurface2);

	G4OpticalSurface* OpPMTSurface3 =
	new G4OpticalSurface("CryPMTWinSurface3");

	OpPMTSurface3->SetType(dielectric_metal);
	OpPMTSurface3->SetModel(unified);
	OpPMTSurface3->SetFinish(polished);

	OpPMTSurface3->SetMaterialPropertiesTable(OpPMTSurfaceProperty);

	G4LogicalBorderSurface* PMTSurface3 =
    new G4LogicalBorderSurface("CryPMTWinSurface3",physiGlass,physiSiPM3,
							   OpPMTSurface3);

	G4OpticalSurface* OpPMTSurface4 =
	new G4OpticalSurface("CryPMTWinSurface4");

	OpPMTSurface4->SetType(dielectric_metal);
	OpPMTSurface4->SetModel(unified);
	OpPMTSurface4->SetFinish(polished);

	OpPMTSurface4->SetMaterialPropertiesTable(OpPMTSurfaceProperty);

	G4LogicalBorderSurface* PMTSurface4 =
    new G4LogicalBorderSurface("CryPMTWinSurface4",physiGlass,physiSiPM4,
							   OpPMTSurface4);

	//Scintillator - MgO reflector bottom

	G4OpticalSurface* OpPowderSurfaceBottom =
	new G4OpticalSurface("PowderSurfaceBottom");

	OpPowderSurfaceBottom->SetType(dielectric_LUT);
	OpPowderSurfaceBottom->SetModel(LUT);
	OpPowderSurfaceBottom->SetFinish(groundteflonair);

	G4LogicalBorderSurface* PowderSurfaceBottom =
    new G4LogicalBorderSurface("PowderSurfaceBottom",physiCrystal,physiReflectorBottom,
							   OpPowderSurfaceBottom);

	//Scintillator - MgO reflector side

	G4OpticalSurface* OpPowderSurfaceWall =
	new G4OpticalSurface("PowderSurfaceWall");

	OpPowderSurfaceWall->SetType(dielectric_LUT);
	OpPowderSurfaceWall->SetModel(LUT);
	OpPowderSurfaceWall->SetFinish(groundteflonair);

	G4LogicalBorderSurface* PowderSurfaceWall =
    new G4LogicalBorderSurface("PowderSurfaceWall",physiCrystal,physiReflectorWall,
							   OpPowderSurfaceWall);

	//Scintillator - Fixator ring

	G4OpticalSurface* OpFixatorRingCrystal =
	new G4OpticalSurface("FixatorRingCrystal");

	OpFixatorRingCrystal->SetType(dielectric_LUT);
	OpFixatorRingCrystal->SetModel(LUT);
	OpFixatorRingCrystal->SetFinish(groundteflonair);

	G4LogicalBorderSurface* FixatorRingCrystal =
    new G4LogicalBorderSurface("FixatorRingCrystal",physiCrystal,physiFixatorRing,
							   OpFixatorRingCrystal);

	// Scintillator box (glass) - Tyvek cover

	G4OpticalSurface* OpTyvekScintCover =
	new G4OpticalSurface("TyvekScintCover");

	OpTyvekScintCover->SetType(dielectric_LUT);
	OpTyvekScintCover->SetModel(LUT);
	OpTyvekScintCover->SetFinish(groundtyvekair);

	G4LogicalBorderSurface* TyvekScintCover =
    new G4LogicalBorderSurface("TyvekScintCover",physiGlass,physiCover,
							   OpTyvekScintCover);

	// Aluminium surface
	
	G4OpticalSurface* OpAluminiumSurface =
	new G4OpticalSurface("AluminiumSurface");

	OpAluminiumSurface->SetType(dielectric_metal);
	OpAluminiumSurface->SetModel(unified);
	OpAluminiumSurface->SetFinish(polished);

	G4MaterialPropertiesTable *OpAluminiumSurfaceProperty = new G4MaterialPropertiesTable();

	//std::vector<G4double> PhotonEnergy = {1.54*eV, 1.65*eV, 1.77*eV, 1.91*eV, 2.07*eV, 2.25*eV, 2.48*eV, 2.61*eV, 
	//											2.82*eV, 2.99*eV, 3.18*eV, 3.31*eV, 3.49*eV, 3.59*eV, 3.81*eV, 4.00*eV};

	std::vector<G4double> AluminiumReflectivity = {0.92, 0.92, 0.92, 0.92, 0.92, 0.92, 0.92, 0.92,
														0.92, 0.92, 0.92, 0.92, 0.92, 0.92, 0.92, 0.92};	

	OpAluminiumSurfaceProperty -> AddProperty("REFLECTIVITY",PhotonEnergy, AluminiumReflectivity, nEntries);

	OpAluminiumSurface->SetMaterialPropertiesTable(OpAluminiumSurfaceProperty);
	
	G4LogicalBorderSurface* AluminiumSurface =
    new G4LogicalBorderSurface("AluminiumSurface",physiGlass,physiBoxWall,
							   OpAluminiumSurface);
 
	/*G4OpticalSurface* OpMylarScintCover =
	new G4OpticalSurface("MylarScintCover");

	OpMylarScintCover->SetType(dielectric_LUT);
	OpMylarScintCover->SetModel(LUT);
	OpMylarScintCover->SetFinish(polishedlumirrorair);

	G4LogicalBorderSurface* TyvekScintCover =
    new G4LogicalBorderSurface("MylarScintCover",physiCrystal,physiWorld,
							   OpMylarScintCover);*/

	//#######################################################


	//#######################################################
	//Detector tube
	//#######################################################

	// Detector body face

	G4Tubs* solidDetectorFace = new G4Tubs("Detector face", 0, DetectorRadius, DetectorFaceThickness/2, StartPhi,DeltaPhi);

	G4LogicalVolume* logicDetectorFace = new G4LogicalVolume(solidDetectorFace,Steel,
														"Detector face");

	G4ThreeVector positionDetectorFace = G4ThreeVector(DetectorSideTranslation,DetectorElevation,(DetectorFaceThickness/2)+
																			DetectorSeparation);

	G4VPhysicalVolume* physiDetectorFace = new G4PVPlacement(0, positionDetectorFace,
														"Detector face",logicDetectorFace,physiWorld,false,0);

	// Detector body wall

	G4Tubs* solidDetectorWall = new G4Tubs("Detector wall", DetectorRadius-DetectorSideThickness, 
															DetectorRadius, DetectorWallLength/2, StartPhi, DeltaPhi);

	G4LogicalVolume* logicDetectorWall = new G4LogicalVolume(solidDetectorWall,Steel,
														"Detector wall");

	G4ThreeVector positionDetectorWall = G4ThreeVector(DetectorSideTranslation,DetectorElevation,(DetectorWallLength/2+DetectorFaceThickness)+
																			DetectorSeparation);


	G4VPhysicalVolume* physiDetectorWall = new G4PVPlacement(0, positionDetectorWall,
														"Detector wall",logicDetectorWall,physiWorld,false,0);

	// Detector body back

	G4Tubs* solidDetectorBack = new G4Tubs("Detector back", 0, DetectorRadius, DetectorBackThickness/2, StartPhi,DeltaPhi);

	G4LogicalVolume* logicDetectorBack = new G4LogicalVolume(solidDetectorBack,Steel,
														"Detector back");

	G4ThreeVector positionDetectorBack = G4ThreeVector(DetectorSideTranslation,DetectorElevation,(DetectorBackThickness/2+DetectorFaceThickness+DetectorWallLength)+
																			DetectorSeparation);

	G4VPhysicalVolume* physiDetectorBack = new G4PVPlacement(0, positionDetectorBack,
														"Detector back",logicDetectorBack,physiWorld,false,0);

	//Curcuit plate 55mm

	G4Tubs* solidCircuit = new G4Tubs("Circuit",0, CircuitPlateRadius, CircuitPlateThickness/2,StartPhi,DeltaPhi);

	G4LogicalVolume* logicCircuit = new G4LogicalVolume(solidCircuit, FR4, "Circuit");

	G4ThreeVector positionCircuit = G4ThreeVector(DetectorSideTranslation,DetectorElevation,(CircuitPlateThickness/2+DetectorFaceThickness+ScintBoxBottomThickness+
																		ReflectorThickness+ScintHalfLength*2+ModelGlassThickness+SiPMLength)+
																		tempScintBoxSeparation+DetectorSeparation);

	G4VPhysicalVolume* physiCircuit = new G4PVPlacement(0, positionCircuit, "Circuit", 
														logicCircuit, physiWorld, false, 0);

	//#######################################################


	//#######################################################
	//Testing stand
	//#######################################################

	//Source-side stand wall

	auto meshStandSideSource = CADMesh::TessellatedMesh::FromSTL("Side_imitation_ascii.stl");
    G4VSolid* solidStandSideSource = meshStandSideSource->GetSolid();

	G4LogicalVolume* logicStandSideSource = new G4LogicalVolume(solidStandSideSource,Steel,"Side_source");

	G4ThreeVector positionStandSideSource = G4ThreeVector(((20-290)*mm),(20)*mm,((90-590)*mm)-SidesSeparation/2);

	G4RotationMatrix* rotYZ90 = new G4RotationMatrix(*rotY270);
	rotYZ90->rotateZ(-90*deg);

	G4VPhysicalVolume* physiStandSideSource = new G4PVPlacement(rotYZ90,positionStandSideSource,
														  "Side_source",logicStandSideSource,
														  physiWorld,false,0);

	//Detector-side stand wall

	auto meshStandSideDetector = CADMesh::TessellatedMesh::FromSTL("Side_imitation_ascii.stl");
    G4VSolid* solidStandSideDetector = meshStandSideDetector->GetSolid();

	G4LogicalVolume* logicStandSideDetector = new G4LogicalVolume(solidStandSideDetector,Steel,"Side_detector");

	G4ThreeVector positionStandSideDetector = G4ThreeVector((-(20-290)*mm),(20)*mm,(-(90-590)*mm)+SidesSeparation/2);

	G4RotationMatrix* rotYZ270 = new G4RotationMatrix(*rotY90);
	rotYZ270->rotateZ(-90*deg);

	G4VPhysicalVolume* physiStandSideDetector = new G4PVPlacement(rotYZ270,positionStandSideDetector,
														  "Side_detector",logicStandSideDetector,
														  physiWorld,false,0);

	//Detector stand

	auto meshDetectorStand = CADMesh::TessellatedMesh::FromSTL("Detector_stand_ascii.stl");
    G4VSolid* solidDetectorStand = meshDetectorStand->GetSolid();

	G4LogicalVolume* logicDetectorStand = new G4LogicalVolume(solidDetectorStand,Steel,"Detector_stand");

	G4ThreeVector positionDetectorStand = G4ThreeVector(0,-8*mm,DetectorSeparation+137.5*mm);

	G4VPhysicalVolume* physiDetectorStand = new G4PVPlacement(rotY270,positionDetectorStand,
														  "Detector_stand",logicDetectorStand,
														  physiWorld,false,0);

	//Detector holder

	auto meshDetectorHolder = CADMesh::TessellatedMesh::FromSTL("Detector_holder_ascii.stl");
    G4VSolid* solidDetectorHolder1 = meshDetectorHolder->GetSolid();

	G4Tubs* solidCylinder1 = new G4Tubs("Cylinder1", 0, DetectorRadius, DetectorWallLength/2, StartPhi, DeltaPhi);

	translation.set(0,DetectorElevation+8*mm,0);	

	G4SubtractionSolid* solidDetectorHolder = new G4SubtractionSolid("Detector_holder", solidDetectorHolder1, solidCylinder1, 
															rotY270, translation);

	G4LogicalVolume* logicDetectorHolder = new G4LogicalVolume(solidDetectorHolder,Steel,"Detector_holder");

	G4ThreeVector positionDetectorHolder = G4ThreeVector(DetectorSideTranslation,-8*mm,DetectorSeparation+137.5*mm);

	G4VPhysicalVolume* physiDetectorHolder = new G4PVPlacement(rotY270,positionDetectorHolder,
														  "Detector_holder",logicDetectorHolder,
														  physiWorld,false,0);

	//Radiation source

	auto meshSource = CADMesh::TessellatedMesh::FromSTL("Source_ascii.stl");
    G4VSolid* solidSource = meshSource->GetSolid();

	G4LogicalVolume* logicSource = new G4LogicalVolume(solidSource,TNF,"Source");

	G4ThreeVector positionSource = G4ThreeVector(191*mm,DetectorElevation,-(101.6/2*mm+DetectorSourceSeparation-DetectorSeparation));

	G4VPhysicalVolume* physiSource = new G4PVPlacement(rotY90,positionSource,
														  "Source",logicSource,
														  physiWorld,false,0);

	//Melt imitator

	G4Box* solidMeltImitator = new G4Box("Melt imitator",MeltImitatorLength/2,MeltImitatorHeight/2,
									MeltImitatorThickness/2);

	G4LogicalVolume* logicMeltImitator = new G4LogicalVolume(solidMeltImitator,Steel,"Melt imitator");

	G4ThreeVector positionMeltImitator = G4ThreeVector(fMeltLevel,290*mm,0);

	G4VPhysicalVolume* physiMeltImitator = new G4PVPlacement(0,positionMeltImitator, "Melt imitator", 
														logicMeltImitator, physiWorld, false, 0);

	//SFC imitator

	/*G4Box* solidSFCImitator = new G4Box("SFC imitator",SFCLevel/2,MeltImitatorHeight/2,
									MeltImitatorThickness/2);

	G4LogicalVolume* logicSFCImitator = new G4LogicalVolume(solidSFCImitator,SFC,"SFC imitator");

	G4ThreeVector positionSFCImitator = G4ThreeVector(fMeltLevel-SFCLevel/2-MeltImitatorLength/2,290*mm,0);

	G4VPhysicalVolume* physiSFCImitator = new G4PVPlacement(0,positionSFCImitator, "SFC imitator", 
														logicSFCImitator, physiWorld, false, 0);*/

	//Face copper plate

	G4Box* solidFacePanel = new G4Box("Face copper plate",SideImitatorPanelLength/2,299*mm/2,
									FaceCopperThickness/2);

	G4LogicalVolume* logicFacePanel = new G4LogicalVolume(solidFacePanel,Copper,"Face copper plate");

	for(i=0; i<2; i++)
	{
		G4ThreeVector positionFacePanel = G4ThreeVector(0,(299/2 + 140 + 1)*mm,FaceCopperThickness/2+SidesSeparation/2-
														(SidesSeparation+FaceCopperThickness)*i);

		G4VPhysicalVolume* physiFacePanel = new G4PVPlacement(0,positionFacePanel, "Face copper plate", 
														logicFacePanel, physiWorld, false, i);
	}

	// Hole for plates (used a lot)

	G4Tubs* solidHole1 = new G4Tubs("Hole1", 0, 44/2*mm, 20*mm, StartPhi,DeltaPhi);

	//Detector copper plate

	G4Box* solidDetectorCopperPanel = new G4Box("Detector copper plate",SideImitatorPanelLength/2,SideImitatorPanelLength/2,
														SecondaryCopperThicknessDetector/2);

	G4VSolid* subtractDetectorCopperPanel = solidDetectorCopperPanel;

	for(i=0; i<4; i++)
	{
		const G4double angle = 360.0/4*i*deg + 45*deg;
		translation.set(sqrt(199.5*199.5*2)*cos(angle)*mm, sqrt(199.5*199.5*2)*sin(angle)*mm, 0);
		subtractDetectorCopperPanel = new G4SubtractionSolid("Detector copper plate cut", subtractDetectorCopperPanel, solidHole1,
															rotZero, translation);
	}

	G4LogicalVolume* logicDetectorCopperPanel = new G4LogicalVolume(subtractDetectorCopperPanel,Copper,"Detector copper plate");

	G4ThreeVector positionDetectorCopperPanel = G4ThreeVector(0,(SideImitatorPanelLength/2 + 40)*mm,
														SecondaryCopperThicknessDetector/2+SidesSeparation/2+FaceCopperThickness);

	G4VPhysicalVolume* physiDetectorCopperPanel = new G4PVPlacement(0,positionDetectorCopperPanel, "Detector copper plate", 
														logicDetectorCopperPanel, physiWorld, false, 0);

	//Detector glass plate

	G4Box* solidDetectorGlassPanel = new G4Box("Detector glass plate",SideImitatorPanelLength/2,SideImitatorPanelLength/2,
														WaterImitatorThicknessDetector/2);

	G4VSolid* subtractDetectorGlassPanel = solidDetectorGlassPanel;

	for(i=0; i<4; i++)
	{
		const G4double angle = 360.0/4*i*deg + 45*deg;
		translation.set(sqrt(199.5*199.5*2)*cos(angle)*mm, sqrt(199.5*199.5*2)*sin(angle)*mm, 0);
		subtractDetectorGlassPanel = new G4SubtractionSolid("Detector glass plate cut", subtractDetectorGlassPanel, solidHole1,
															rotZero, translation);
	}

	G4LogicalVolume* logicDetectorGlassPanel = new G4LogicalVolume(subtractDetectorGlassPanel,PMMA,"Detector glass plate");

	G4ThreeVector positionDetectorGlassPanel = G4ThreeVector(0,(SideImitatorPanelLength/2 + 40)*mm,
														WaterImitatorThicknessDetector/2+SidesSeparation/2+
														FaceCopperThickness+SecondaryCopperThicknessDetector);

	G4VPhysicalVolume* physiDetectorGlassPanel = new G4PVPlacement(0,positionDetectorGlassPanel, "Detector glass plate", 
														logicDetectorGlassPanel, physiWorld, false, 0);

	//Detector steel plate

	G4Box* solidDetectorSteelPanel = new G4Box("Detector steel plate",SideImitatorPanelLength/2,SideImitatorPanelLength/2,
														BackSteelThicknessDetector/2);

	G4VSolid* subtractDetectorSteelPanel = solidDetectorSteelPanel;

	for(i=0; i<4; i++)
	{
		const G4double angle = 360.0/4*i*deg + 45*deg;
		translation.set(sqrt(199.5*199.5*2)*cos(angle)*mm, sqrt(199.5*199.5*2)*sin(angle)*mm, 0);
		subtractDetectorSteelPanel = new G4SubtractionSolid("Detector steel plate cut", subtractDetectorSteelPanel, solidHole1,
															rotZero, translation);
	}

	G4LogicalVolume* logicDetectorSteelPanel = new G4LogicalVolume(subtractDetectorSteelPanel,Steel,"Detector steel plate");

	G4ThreeVector positionDetectorSteelPanel = G4ThreeVector(0,(SideImitatorPanelLength/2 + 40)*mm,
														BackSteelThicknessDetector/2+SidesSeparation/2+
														FaceCopperThickness+SecondaryCopperThicknessDetector+
														WaterImitatorThicknessDetector);

	G4VPhysicalVolume* physiDetectorSteelPanel = new G4PVPlacement(0,positionDetectorSteelPanel, "Detector steel plate", 
														logicDetectorSteelPanel, physiWorld, false, 0);


	//Source copper plate

	G4Box* solidSourceCopperPanel = new G4Box("Source copper plate",SideImitatorPanelLength/2,SideImitatorPanelLength/2,
														SecondaryCopperThicknessSource/2);

	G4VSolid* subtractSourceCopperPanel = solidSourceCopperPanel;

	for(i=0; i<4; i++)
	{
		const G4double angle = 360.0/4*i*deg + 45*deg;
		translation.set(sqrt(199.5*199.5*2)*cos(angle)*mm, sqrt(199.5*199.5*2)*sin(angle)*mm, 0);
		subtractSourceCopperPanel = new G4SubtractionSolid("Detector source plate cut", subtractSourceCopperPanel, solidHole1,
															rotZero, translation);
	}

	G4LogicalVolume* logicSourceCopperPanel = new G4LogicalVolume(subtractSourceCopperPanel,Copper,"Source copper plate");

	G4ThreeVector positionSourceCopperPanel = G4ThreeVector(0,(SideImitatorPanelLength/2 + 40)*mm,
														-(SecondaryCopperThicknessSource/2+SidesSeparation/2+FaceCopperThickness));

	G4VPhysicalVolume* physiSourceCopperPanel = new G4PVPlacement(0,positionSourceCopperPanel, "Source copper plate", 
														logicSourceCopperPanel, physiWorld, false, 0);

	//Source glass plate

	G4Box* solidSourceGlassPanel = new G4Box("Source glass plate",SideImitatorPanelLength/2,SideImitatorPanelLength/2,
														WaterImitatorThicknessSource/2);

	G4VSolid* subtractSourceGlassPanel = solidSourceGlassPanel;

	for(i=0; i<4; i++)
	{
		const G4double angle = 360.0/4*i*deg + 45*deg;
		translation.set(sqrt(199.5*199.5*2)*cos(angle)*mm, sqrt(199.5*199.5*2)*sin(angle)*mm, 0);
		subtractSourceGlassPanel = new G4SubtractionSolid("Source glass plate cut", subtractSourceGlassPanel, solidHole1,
															rotZero, translation);
	}

	G4LogicalVolume* logicSourceGlassPanel = new G4LogicalVolume(subtractSourceGlassPanel,PMMA,"Source glass plate");

	G4ThreeVector positionSourceGlassPanel = G4ThreeVector(0,(SideImitatorPanelLength/2 + 40)*mm,
														-(WaterImitatorThicknessSource/2+SidesSeparation/2+
														FaceCopperThickness+SecondaryCopperThicknessSource));

	G4VPhysicalVolume* physiSourceGlassPanel = new G4PVPlacement(0,positionSourceGlassPanel, "Source glass plate", 
														logicSourceGlassPanel, physiWorld, false, 0);

	//Source steel plate

	G4Box* solidSourceSteelPanel = new G4Box("Source steel plate",SideImitatorPanelLength/2,SideImitatorPanelLength/2,
														BackSteelThicknessSource/2);

	G4VSolid* subtractSourceSteelPanel = solidSourceSteelPanel;

	for(i=0; i<4; i++)
	{
		const G4double angle = 360.0/4*i*deg + 45*deg;
		translation.set(sqrt(199.5*199.5*2)*cos(angle)*mm, sqrt(199.5*199.5*2)*sin(angle)*mm, 0);
		subtractSourceSteelPanel = new G4SubtractionSolid("Source steel plate cut", subtractSourceSteelPanel, solidHole1,
															rotZero, translation);
	}

	G4LogicalVolume* logicSourceSteelPanel = new G4LogicalVolume(subtractSourceSteelPanel,Steel,"Source steel plate");

	G4ThreeVector positionSourceSteelPanel = G4ThreeVector(0,(SideImitatorPanelLength/2 + 40)*mm,
														-(BackSteelThicknessSource/2+SidesSeparation/2+
														FaceCopperThickness+SecondaryCopperThicknessSource+
														WaterImitatorThicknessSource));

	G4VPhysicalVolume* physiSourceSteelPanel = new G4PVPlacement(0,positionSourceSteelPanel, "Source steel plate", 
														logicSourceSteelPanel, physiWorld, false, 0);


	//#######################################################



	//------------------------------------------------------
	// visualization attributes
	//------------------------------------------------------

	//logicWorld->SetVisAttributes(G4VisAttributes::Invisible);

	//Green color for scintillator crystal
	G4VisAttributes* Att1= new G4VisAttributes(G4Colour(0.0,1.0,0.0));
	logicCrystal->SetVisAttributes(Att1);

	//Blue color for SiPM
	G4VisAttributes* Att3= new G4VisAttributes(G4Colour(0.0,0.0,1.0));
	Att3->SetForceSolid(true);
	logicSiPM1->SetVisAttributes(Att3);
	logicSiPM2->SetVisAttributes(Att3);

	logicSiPM3->SetVisAttributes(Att3);
	logicSiPM4->SetVisAttributes(Att3);

	/*logicSiPM5->SetVisAttributes(Att3);
	logicSiPM6->SetVisAttributes(Att3);

	logicSiPM7->SetVisAttributes(Att3);
	logicSiPM8->SetVisAttributes(Att3);*/

	/*logicSiPM9->SetVisAttributes(Att3);
	logicSiPM10->SetVisAttributes(Att3);

	logicSiPM11->SetVisAttributes(Att3);
	logicSiPM12->SetVisAttributes(Att3);*/

	/*logicSiPM13->SetVisAttributes(Att3);
	logicSiPM14->SetVisAttributes(Att3);

	logicSiPM15->SetVisAttributes(Att3);
	logicSiPM16->SetVisAttributes(Att3);*/

	//Light blue for scintilator box
	G4VisAttributes* Att4= new G4VisAttributes(G4Colour(0.0,1.0,1.0));
	Att4->SetForceSolid(true);

    logicBoxWall->SetVisAttributes(Att4);
    logicBoxBottom->SetVisAttributes(Att4);

	//Pink for detector body (bottom)
	G4VisAttributes* Att5= new G4VisAttributes(G4Colour(1.0,0.0,0.5));
	Att5->SetForceSolid(true);

    logicDetectorFace->SetVisAttributes(Att5);

	//Pink for detector body (wall)
	G4VisAttributes* Att6= new G4VisAttributes(G4Colour(1.0,0.0,0.6,0.3));
	Att6->SetForceSolid(true);

    logicDetectorWall->SetVisAttributes(Att6);

	//Pink for detector body (flange)
	G4VisAttributes* Att7= new G4VisAttributes(G4Colour(1.0,0.0,0.4));
	Att7->SetForceSolid(true);

    logicDetectorBack->SetVisAttributes(Att7);

	//Green for circuit plates
	G4VisAttributes* Att9= new G4VisAttributes(G4Colour(0.0,0.7,0.0));
	Att9->SetForceSolid(true);

    logicCircuit->SetVisAttributes(Att9);

	//White color for the reflector
	G4VisAttributes* Att15= new G4VisAttributes(G4Colour(0.95,0.95,0.95));
	Att15->SetForceSolid(true);
	logicReflectorWall->SetVisAttributes(Att15);
	logicReflectorBottom->SetVisAttributes(Att15);

	//White color for the fixator ring
	G4VisAttributes* Att16= new G4VisAttributes(G4Colour(0.9,0.9,0.9));
	Att16->SetForceSolid(true);
	logicFixatorRing->SetVisAttributes(Att16);

	//Light yellow color for glass
	G4VisAttributes* Att17= new G4VisAttributes(G4Colour(0.85,1.0,0.2,0.5));
	Att17->SetForceSolid(true);
	logicGlass->SetVisAttributes(Att17);

	//White-ish for tyvek glass cover
	G4VisAttributes* Att18= new G4VisAttributes(G4Colour(0.7,0.7,0.7,0.25));
	Att18->SetForceSolid(true);
	logicCover->SetVisAttributes(Att18);

	//Grey for stand sides
	G4VisAttributes* Att19= new G4VisAttributes(G4Colour(0.4,0.4,0.4));
	Att19->SetForceSolid(true);
	logicStandSideSource->SetVisAttributes(Att19);
	logicStandSideDetector->SetVisAttributes(Att19);

	//Grey for detector stand
	G4VisAttributes* Att20= new G4VisAttributes(G4Colour(0.5,0.5,0.5));
	Att20->SetForceSolid(true);
	logicDetectorStand->SetVisAttributes(Att20);

	//Grey for detector holder
	G4VisAttributes* Att21= new G4VisAttributes(G4Colour(0.6,0.6,0.6));
	Att21->SetForceSolid(true);
	logicDetectorHolder->SetVisAttributes(Att21);

	//Yellow for melt imitation
	G4VisAttributes* Att22= new G4VisAttributes(G4Colour(0.75,0.75,0.0));
	Att22->SetForceSolid(true);
	logicMeltImitator->SetVisAttributes(Att22);

	//Orange for gamma source
	G4VisAttributes* Att23= new G4VisAttributes(G4Colour(0.8,0.5,0.1));
	Att23->SetForceSolid(true);
	logicSource->SetVisAttributes(Att23);

	//Red for copper side panels
	G4VisAttributes* Att24= new G4VisAttributes(G4Colour(1.0,0.0,0.0));
	Att24->SetForceSolid(true);
	logicFacePanel->SetVisAttributes(Att24);
	logicDetectorCopperPanel->SetVisAttributes(Att24);
	logicSourceCopperPanel->SetVisAttributes(Att24);

	//Blue for MPPA (organic glass) side panels
	G4VisAttributes* Att25= new G4VisAttributes(G4Colour(0.0,0.0,0.55));
	Att25->SetForceSolid(true);
	logicDetectorGlassPanel->SetVisAttributes(Att25);
	logicSourceGlassPanel->SetVisAttributes(Att25);

	//Light grey for steel side panels
	G4VisAttributes* Att26= new G4VisAttributes(G4Colour(0.8,0.8,0.8));
	Att26->SetForceSolid(true);
	logicDetectorSteelPanel->SetVisAttributes(Att26);
	logicSourceSteelPanel->SetVisAttributes(Att26);

	//Light-ish grey for SFC imitator
	/*G4VisAttributes* Att27 = new G4VisAttributes(G4Colour(0.5,0.5,0.5,0.5));
	Att27->SetForceSolid(true);
	logicSFCImitator->SetVisAttributes(Att27);*/

	G4cout << G4endl << "Water level detector construction cc: " << fWaterLevel << G4endl;
	G4cout << G4endl << "Water density detector construction cc: " << fWaterDensity << G4endl;
	G4cout << G4endl << "Melt introduction detector construction cc: " << fMeltLevel << G4endl;

	//
	// always return the physical World
	//

	return physiWorld;
}

void DetectorConstruction::SetWaterLevel(G4double level)
{
	fWaterLevel = level;
	G4RunManager::GetRunManager()->ReinitializeGeometry();
}

void DetectorConstruction::SetWaterDensity(G4double density)
{
	fWaterDensity = density;
	G4RunManager::GetRunManager()->ReinitializeGeometry();
}

void DetectorConstruction::SetMeltLevel(G4double meltLevel)
{
	fMeltLevel = meltLevel;
	G4RunManager::GetRunManager()->ReinitializeGeometry();
}

	// Pipe

	/*G4Tubs* solidPipe = new G4Tubs("Pipe",PipeInnerRadius, PipeOuterRadius, PipeHalfLength,StartPhi,DeltaPhi);

	G4LogicalVolume* logicPipe = new G4LogicalVolume(solidPipe,Steel,"Pipe");

	G4ThreeVector positionPipe = G4ThreeVector(0.*cm,0.*cm,0.*cm);

	G4VPhysicalVolume* physiPipe = new G4PVPlacement(rotY90,positionPipe,
														  "Pipe",logicPipe,
														  physiWorld,false,0);

	// Water filling

	G4Tubs* solidWater1 = new G4Tubs("Water1",0 , PipeInnerRadius, PipeHalfLength, StartPhi,DeltaPhi);

	// +10cm is for subtraction borders to not intersect because it makes Geant4 terribly unhappy
	G4Box* solidWater2 = new G4Box("Water2", 1.0*m, (fWaterLevel+10*cm)/2, PipeHalfLength+10*cm);

	translation.set(0, -(fWaterLevel+10*cm)/2 + PipeInnerRadius + 10*cm, 0);

	G4SubtractionSolid* subtractionWater = new G4SubtractionSolid("Water", solidWater1, solidWater2, rotZero, translation);

	G4LogicalVolume* logicWater = new G4LogicalVolume(subtractionWater,Water,"Water");

	G4ThreeVector positionWater = G4ThreeVector(0.*cm,0.*cm,0.*cm);

	G4VPhysicalVolume* physiWater = new G4PVPlacement(rotY90,positionWater,
														  "Water",logicWater,
														  physiWorld,false,0);*/

	//Yellow color for pipe
	/*G4VisAttributes* Att2= new G4VisAttributes(G4Colour(1.0,1.0,0.0,0.9));
	Att2->SetForceSolid(true);
	logicPipe->SetVisAttributes(Att2);*/

	//Dark blue for water
	/*G4VisAttributes* Att19= new G4VisAttributes(G4Colour(0.05,0.10,0.6,0.50));
	Att19->SetForceSolid(true);
	logicWater->SetVisAttributes(Att19);*/

	
	// Detector body bottom

	/*G4Tubs* solidDetectorBottom1 = new G4Tubs("DetectorBottom1", 0, 63.5/2*mm, 1.0/2*mm, StartPhi,DeltaPhi);
	G4Tubs* solidDetectorBottom2 = new G4Tubs("DetectorBottom2", 0, 60.5/2*mm, 2.0/2*mm, StartPhi,DeltaPhi);
	G4Tubs* solidDetectorBottom3 = new G4Tubs("DetectorBottom3", 13.5/2*mm, 15.5/2*mm, 3.0/2*mm, StartPhi,DeltaPhi);

	translation.set(0, 0, 0.5*mm);	

	G4UnionSolid* unionDetectorBottomHalf = new G4UnionSolid("DetectorBottomHalf", solidDetectorBottom1, solidDetectorBottom2, 
															rotZero, translation);

	translation.set(0, 0, 2.0*mm);

	G4UnionSolid* unionDetectorBottom = new G4UnionSolid("Detector Bottom", unionDetectorBottomHalf, solidDetectorBottom3,
	            											rotZero, translation);

	G4LogicalVolume* logicDetectorBottom = new G4LogicalVolume(unionDetectorBottom,Steel,
														"Detector bottom");*/

	/*G4ThreeVector positionDetectorBottom = G4ThreeVector(0,0,PipeOuterRadius+DetectorSeparation-
													ScintHalfLength-ScintBoxBottomThickness/2);*/

	/*G4ThreeVector positionDetectorBottom = G4ThreeVector(0,0,0.5*mm+PipeOuterRadius+DetectorSeparation);

	G4VPhysicalVolume* physiDetectorBottom = new G4PVPlacement(0, positionDetectorBottom,
														"Detector bottom",logicDetectorBottom,physiWorld,false,0);*/

	// Detector body wall

	/*G4Tubs* solidDetectorWall = new G4Tubs("Detector wall",
											60.5/2*mm, 63.5/2*mm , 140/2*mm, StartPhi,DeltaPhi);

	G4LogicalVolume* logicDetectorWall = new G4LogicalVolume(solidDetectorWall,Steel,
														"Detector wall");

	G4ThreeVector positionDetectorWall = G4ThreeVector(0,0,70.0*mm+1.0*mm+PipeOuterRadius+DetectorSeparation);


	G4VPhysicalVolume* physiDetectorWall = new G4PVPlacement(0, positionDetectorWall,
														"Detector wall",logicDetectorWall,physiWorld,false,0);*/

	// Detector flange boolean solid

	/*G4Tubs* solidDetectorFlange1 = new G4Tubs("DetectorFlange1", 0, 95.0/2*mm, 4.0/2*mm, StartPhi,DeltaPhi);
	G4Tubs* solidDetectorFlange2 = new G4Tubs("DetectorFlange2", 0, 60.5/2*mm, 4.0*mm, StartPhi,DeltaPhi);
	G4Tubs* solidDetectorFlange3 = new G4Tubs("DetectorFlange3", 0, 63.5/2*mm, 4.0*mm, StartPhi,DeltaPhi);
	G4Tubs* solidDetectorFlange4 = new G4Tubs("DetectorFlange4", 70.0/2*mm, 74.4/2*mm, 4.0*mm, StartPhi,DeltaPhi);
	G4Tubs* solidHolesFlange = new G4Tubs("HolesFlange", 0, 5.5/2*mm, 4.0*mm, StartPhi,DeltaPhi);

	G4SubtractionSolid* subtractDetectorFlangeCut1 = new G4SubtractionSolid("DetectorFlangeCut1", solidDetectorFlange1, solidDetectorFlange2);

	translation.set(0, 0, -4.0*mm);

	G4SubtractionSolid* subtractDetectorFlangeCut2 = new G4SubtractionSolid("DetectorFlangeCut2", subtractDetectorFlangeCut1, solidDetectorFlange3, 
															rotZero, translation);

	translation.set(0, 0, 4.0*mm);

	G4SubtractionSolid* subtractDetectorFlangeCut3 = new G4SubtractionSolid("DetectorFlangeCut3", subtractDetectorFlangeCut2, solidDetectorFlange4, 
															rotZero, translation);

	G4SubtractionSolid* subtractDetectorFlangeCut4 = subtractDetectorFlangeCut3;
	for(i=0; i<6; i++)
	{
		const G4double angle = 360.0/6*i*deg + 30.0*deg;
		translation.set(42.5*cos(angle)*mm, 42.5*sin(angle)*mm, 0);
		subtractDetectorFlangeCut4 = new G4SubtractionSolid("DetectorFlangeCut4", subtractDetectorFlangeCut4, solidHolesFlange,
															rotZero, translation);
	}

	G4LogicalVolume* logicDetectorFlange = new G4LogicalVolume(subtractDetectorFlangeCut4,Steel,
														"Detector flange");*/

	/*G4ThreeVector positionDetectorBottom = G4ThreeVector(0,0,PipeOuterRadius+DetectorSeparation-
													ScintHalfLength-ScintBoxBottomThickness/2);*/

	/*G4ThreeVector positionDetectorFlange= G4ThreeVector(0,0,2.0*mm+139.0*mm+PipeOuterRadius+DetectorSeparation);

	G4VPhysicalVolume* physiDetectorFlange = new G4PVPlacement(0, positionDetectorFlange,
														"Detector flange",logicDetectorFlange,physiWorld,false,0);*/

	// Detector cap boolean solid

	/*G4Tubs* solidDetectorCap1 = new G4Tubs("DetectorCap1", 0, 95.0/2*mm, 9.0/2*mm, StartPhi,DeltaPhi);
	G4Tubs* solidDetectorCap2 = new G4Tubs("DetectorCap2", 0, 16.1/2*mm, 5.0*mm, StartPhi,DeltaPhi);
	G4Tubs* solidDetectorCap3 = new G4Tubs("DetectorCap3", 0, 38.0/2*mm, 5.0*mm, StartPhi,DeltaPhi);

	//outer radius 95.2 != 95.0 to prevent border exceptions in boolean subtracting
	G4Tubs* solidDetectorCap4 = new G4Tubs("DetectorCap4", 74.2/2*mm, 95.2/2*mm, 5.0*mm, StartPhi,DeltaPhi);

	G4Tubs* solidDetectorCap5 = new G4Tubs("DetectorCap5", 50.0/2*mm, 70.2/2*mm, 5.0*mm, StartPhi,DeltaPhi);

	//outer and inner radii changed 70.2->70.0 and 74.2->74.4 for the same reason - avoiding border exceptions in boolean subtracting
	G4Tubs* solidDetectorCap6 = new G4Tubs("DetectorCap6", 70.0/2*mm, 74.4/2*mm, 5.0*mm, StartPhi,DeltaPhi);
	G4Tubs* solidHolesCap = new G4Tubs("HolesCap", 0, 5.5/2*mm, 100.0*mm, StartPhi,DeltaPhi);
	G4Tubs* solidHolesCapThreaded = new G4Tubs("HolesCapThreaded", 0, 3.0/2*mm, 50.0*mm, StartPhi,DeltaPhi);

	G4SubtractionSolid* subtractDetectorCapCut1 = new G4SubtractionSolid("DetectorCapCut1", solidDetectorCap1, solidDetectorCap2);

	translation.set(0, 0, -2.5*mm);

	G4SubtractionSolid* subtractDetectorCapCut2 = new G4SubtractionSolid("DetectorCapCut2", subtractDetectorCapCut1, solidDetectorCap3, 
															rotZero, translation);

	translation.set(0, 0, -2.5*mm);

	G4SubtractionSolid* subtractDetectorCapCut3 = new G4SubtractionSolid("DetectorCapCut3", subtractDetectorCapCut2, solidDetectorCap4, 
															rotZero, translation);

	translation.set(0, 0, -2.5*mm);

	G4SubtractionSolid* subtractDetectorCapCut4 = new G4SubtractionSolid("DetectorCapCut4", subtractDetectorCapCut3, solidDetectorCap5, 
															rotZero, translation);

	translation.set(0, 0, -4.0*mm);

	G4SubtractionSolid* subtractDetectorCapCut5 = new G4SubtractionSolid("DetectorCapCut5", subtractDetectorCapCut4, solidDetectorCap6, 
															rotZero, translation);

	G4LogicalVolume* logicDetectorCap = new G4LogicalVolume(subtractDetectorCapCut5,Steel,
														"Detector cap");

	G4ThreeVector positionDetectorCap= G4ThreeVector(0,0,4.5*mm+136.0*mm+PipeOuterRadius+DetectorSeparation);

	G4VPhysicalVolume* physiDetectorCap = new G4PVPlacement(0, positionDetectorCap,
														"Detector cap",logicDetectorCap,physiWorld,false,0);*/

	//Curcuit plates 60mm

	/*G4Tubs* solidCircuit = new G4Tubs("Circuit",0, CircuitPlateRadius, CircuitPlateThickness/2,StartPhi,DeltaPhi);

	G4LogicalVolume* logicCircuit = new G4LogicalVolume(solidCircuit, FR4, "Curcuit");

	for(i=0; i<3; i++)
	{
		G4ThreeVector positionCircuit = G4ThreeVector(0,0,-CircuitPlateThickness/2-i*(13.0*mm+CircuitPlateThickness)+
														PipeOuterRadius+DetectorSeparation+113.0*mm);

		G4VPhysicalVolume* physiCircuit = new G4PVPlacement(0, positionCircuit, "Circuit", 
														logicCircuit, physiWorld, false, i);
	}*/

	//G4ThreeVector positionCircuit = G4ThreeVector(0,0,0);

	/*G4VPhysicalVolume* physiCircuit = new G4PVPlacement(0, positionCircuit, "Circuit", 
														logicCircuit, physiWorld, false, 0);*/

	//Circuit plate small

	/*G4Tubs* solidCircuitSmall = new G4Tubs("Circuit small",0, CircuitPlateSmallRadius, CircuitPlateSmallThickness/2,StartPhi,DeltaPhi);

	G4LogicalVolume* logicCircuitSmall = new G4LogicalVolume(solidCircuitSmall, FR4, "Curcuit small");

	G4ThreeVector positionCircuitSmall = G4ThreeVector(0,0,-CircuitPlateSmallThickness/2+PipeOuterRadius+
															DetectorSeparation+(113.0-CircuitPlateThickness*3-13.0*2)*mm-7*mm);

	G4VPhysicalVolume* physiCircuitSmall = new G4PVPlacement(0, positionCircuitSmall, "Circuit small", 
															logicCircuitSmall, physiWorld, false, 0);*/
	

	//G4ThreeVector positionCircuit = G4ThreeVector(0,0,0);

	/*G4VPhysicalVolume* physiCircuit = new G4PVPlacement(0, positionCircuit, "Circuit", 
														logicCircuit, physiWorld, false, 0);*/

	//Polygons for bolts

	/*std::vector<G4TwoVector> polygon(HexagonSides);
	G4double angle = twopi/HexagonSides;

	G4TwoVector offsetA(0,0), offsetB(0,0);
	G4double scaleA = 1, scaleB = 1;*/

	//Brass bolts

	/*G4double BrassBoltLength = 23*mm;
	G4double BrassBoltRmax = 2.5*mm;

	for(G4int i=0; i<HexagonSides; ++i)
	{
		G4double phi = i*angle;
		G4double cosphi = std::cos(phi);
		G4double sinphi = std::sin(phi);
		polygon[i].set(BrassBoltRmax*cosphi, BrassBoltRmax*sinphi);
	}
                                                                                               
	G4VSolid* solidBrassBolt = new G4ExtrudedSolid("Brass bolt", polygon, BrassBoltLength/2*mm, offsetA, scaleA, offsetB, scaleB);

	G4LogicalVolume* logicBrassBolt = new G4LogicalVolume(solidBrassBolt, L63, "Brass bolt");

	for(i=0; i<2; i++)
	{
		const G4double angle = 360.0/2*i*deg + 90.0*deg;

		G4ThreeVector positionBrassBolt = G4ThreeVector(22.0*cos(angle)*mm, 22.0*sin(angle)*mm,
														-BrassBoltLength/2+PipeOuterRadius+DetectorSeparation+136*mm);
		
		G4VPhysicalVolume* physiBrassBolt = new G4PVPlacement(0, positionBrassBolt, "Brass bolt", 
														logicBrassBolt, physiWorld, false, i);
	}*/

	//G4ThreeVector positionBrassBolt = G4ThreeVector(0,0,0);

	/*G4VPhysicalVolume* physiBrassBolt = new G4PVPlacement(0,positionBrassBolt, "Brass bolt", 
														logicBrassBolt, physiWorld, false, 0);*/

	//PLA bolts

	/*G4double PLABoltLength = 13*mm;
	G4double PLABoltRmax = 3.0*mm;

	for(G4int i=0; i<HexagonSides; ++i)
	{
		G4double phi = i*angle;
		G4double cosphi = std::cos(phi);
		G4double sinphi = std::sin(phi);
		polygon[i].set(PLABoltRmax*cosphi, PLABoltRmax*sinphi);
	}
                                                                                               
	G4VSolid* solidPLABolt = new G4ExtrudedSolid("PLA bolt", polygon, PLABoltLength/2*mm, offsetA, scaleA, offsetB, scaleB);

	G4LogicalVolume* logicPLABolt = new G4LogicalVolume(solidPLABolt, L63, "PLA bolt");

	for(i=0; i<2; i++)
	{
		const G4double angle = 360.0/2*i*deg + 90.0*deg;

		for(k=0; k<2; k++)
		{
			G4ThreeVector positionPLABolt = G4ThreeVector(22.0*cos(angle)*mm, 22.0*sin(angle)*mm,
														-PLABoltLength/2+PipeOuterRadius+DetectorSeparation+
														113*mm-(k+1)*CircuitPlateThickness-k*13*mm);
		
			G4VPhysicalVolume* physiPLABolt = new G4PVPlacement(0, positionPLABolt, "PLA bolt",
														logicPLABolt, physiWorld, false, i*2+k);
		}
	}*/

	//Small to big circuit connectors

	/*G4double SBConnectorLength = 6.0*mm;
	G4double SBConnectorWidth = 3.0*mm;
	G4double SBConnectorHeight = 7.0*mm;

	G4Box* solidSBConnector = new G4Box("SBConnector",SBConnectorLength/2,SBConnectorWidth/2,SBConnectorHeight/2);

	G4LogicalVolume* logicSBConnector = new G4LogicalVolume(solidSBConnector, PBC, "SBConnector");

	for(i=0; i<4; i++)
	{
		const G4double angle = 360.0/4*i*deg;
		
		G4ThreeVector positionSBConnector = G4ThreeVector(12.0*cos(angle)*mm, 12.0*sin(angle)*mm,
														-SBConnectorHeight/2+PipeOuterRadius+DetectorSeparation+
														113*mm-3*CircuitPlateThickness-2*13.0*mm);

		auto rotSBConnector = new G4RotationMatrix();
		rotSBConnector->rotateZ(90*(i+1)*deg);

		G4VPhysicalVolume* physiSBConnector = new G4PVPlacement(rotSBConnector, positionSBConnector, "SBConnector",
														logicSBConnector, physiWorld, false, i);
	}*/

	//Simulating a spring

	/*G4double SpringThickness = 1.0*mm;
	G4double SpringDiameter = 13.5*mm;

	G4Tubs* solidSpring = new G4Tubs("Spring", SpringDiameter/2-SpringThickness, SpringDiameter/2, SpringThickness/2,StartPhi,DeltaPhi);

	G4LogicalVolume* logicSpring = new G4LogicalVolume(solidSpring, Steel, "Spring");

	for(i=0; i<5; i++)
	{
		G4ThreeVector positionSpring = G4ThreeVector(0,0,SpringThickness/2+PipeOuterRadius+DetectorSeparation+2.0*mm+
														i*(12.5-1)/4*mm);

		G4VPhysicalVolume* physiSpring = new G4PVPlacement(0, positionSpring, "Spring", 
														logicSpring, physiWorld, false, i);
	}*/

	//Pink for detector body (bottom)
	/*G4VisAttributes* Att5= new G4VisAttributes(G4Colour(1.0,0.0,0.5));
	Att5->SetForceSolid(true);

    logicDetectorBottom->SetVisAttributes(Att5);

	//Pink for detector body (wall)
	G4VisAttributes* Att6= new G4VisAttributes(G4Colour(1.0,0.0,0.6,0.3));
	Att6->SetForceSolid(true);

    logicDetectorWall->SetVisAttributes(Att6);

	//Pink for detector body (flange)
	G4VisAttributes* Att7= new G4VisAttributes(G4Colour(1.0,0.0,0.4));
	Att7->SetForceSolid(true);

    logicDetectorFlange->SetVisAttributes(Att7);

	//Pink for detector body (cap)
	G4VisAttributes* Att8= new G4VisAttributes(G4Colour(0.9,0.0,1.0));
	Att8->SetForceSolid(true);

    logicDetectorCap->SetVisAttributes(Att8);

	//Green for circuit plates
	G4VisAttributes* Att9= new G4VisAttributes(G4Colour(0.0,0.7,0.0));
	Att9->SetForceSolid(true);

    logicCircuit->SetVisAttributes(Att9);

	//Orange for brass bolts
	G4VisAttributes* Att10= new G4VisAttributes(G4Colour(1.0,0.6,0.0));
	Att10->SetForceSolid(true);

    logicBrassBolt->SetVisAttributes(Att10);

	//Light grey for PLA bolts
	G4VisAttributes* Att11= new G4VisAttributes(G4Colour(0.85,0.85,0.85));
	Att11->SetForceSolid(true);

    logicPLABolt->SetVisAttributes(Att11);

	//Green for small circuit
	G4VisAttributes* Att12= new G4VisAttributes(G4Colour(0.0,0.7,0.0));
	Att12->SetForceSolid(true);

    logicCircuitSmall->SetVisAttributes(Att12);

	//Dark grey for cmall-to-big connectors
	G4VisAttributes* Att13= new G4VisAttributes(G4Colour(0.2,0.2,0.2));
	Att13->SetForceSolid(true);

    logicSBConnector->SetVisAttributes(Att13);

	//Yellow for simulated spring segments
	G4VisAttributes* Att14= new G4VisAttributes(G4Colour(1.0,0.9,0.0));
	Att14->SetForceSolid(true);

    logicSpring->SetVisAttributes(Att14);*/