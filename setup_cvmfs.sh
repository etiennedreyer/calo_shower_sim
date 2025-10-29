export CURRENTDIR=$(pwd)
echo "Setting up GEANT4"
source /cvmfs/sft.cern.ch/lcg/releases/LCG_104/Geant4/11.1.2/x86_64-el9-gcc11-opt/Geant4-env.sh
cd /cvmfs/sft.cern.ch/lcg/releases/LCG_104/Geant4/11.1.2/x86_64-el9-gcc11-opt/share/Geant4/geant4make/
echo "Setting up Geant4make"
source /cvmfs/sft.cern.ch/lcg/releases/LCG_104/Geant4/11.1.2/x86_64-el9-gcc11-opt/share/Geant4/geant4make/geant4make.sh
echo "Setting up ROOT"
source /cvmfs/sft.cern.ch/lcg/releases/LCG_104/ROOT/6.28.04/x86_64-el9-gcc11-opt/ROOT-env.sh
echo "Setting up CMake"
source /cvmfs/sft.cern.ch/lcg/releases/LCG_104/CMake/3.26.2/x86_64-el9-gcc11-opt/CMake-env.sh
echo "Setting up cmaketools"
source /cvmfs/sft.cern.ch/lcg/releases/LCG_104/cmaketools/1.8/x86_64-el9-gcc11-opt/cmaketools-env.sh
cd $CURRENTDIR