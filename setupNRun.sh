# change depending on  
SOME_PORT=/dev/cu.usbmodem2101
. $HOME/esp/esp-idf/export.sh
idf.py set-target esp32c6


idf.py build
## monitor isn't that important because there is no logging
idf.py -p $SOME_PORT flash monitor