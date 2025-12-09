sudo apt remove cipherproject
cmake ..
make
cpack
sudo apt install ./chiperprojectRGR.deb
