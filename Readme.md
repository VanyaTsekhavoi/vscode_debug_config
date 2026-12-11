# A small hint on a vscode build/debug configuration for the ARM MCUs

This repo is targeting to provide a several templates for convinient debugging of embedded devices with
ARM architecture and linux desktop applications in Visual Studio Code.
Folders:

# I. ARM

This configuration targets the ARM MCUs build/debug activities. Follow instructions in each for the details. But, briefly:

.vscode folder:
>- ./target_microcontroller folder is used for the optional, but really useful, MCU-dependent information.
>- launch.json - necessary VS Code basic debug file.
>- c_cpp_properties.json - optional file.
>- tasks.json - 

.devcontainer folder:
>- devcontainer.json - a Dev Container extensions' config file.
>- Dockerfile - an image creation file.

Makefile.gdb.mk - a non-conflicting makefile for the debug purposes.
*.gdbinit - GDB client related files.

On a linux machine you may found following files in the directories:
- .svd files must be searched through the internet.
- openocd_target.cfg file copy from /usr/local/share/openocd/scripts/board or your own OpenOCD installation directory.

# II. Linux

# III. Useful notes

# IV. Useful commands (Uart characters exchange):

- Change serial device settings:
    stty -F /dev/ttyACM0 115200 raw -echo
- Recieve from the MCU:
    cat /dev/ttyACM0
- Send to the MCU:
    echo -en "hello\r" > /dev/ttyACM0
- Save log to a file:
    rm -f /path/to/file && cat /dev/ttyACM0 > /path/to/file
- Find a file by an extension and name-incorporated symbols:
    find . -name '*.extension' -print | grep -i "specific_symbol"
    find . -name '*.extension1' -o -name '*.extension2' -print | grep -i "specific_symbol"
- Copy files with ssh (Add -O if not working):
    Basic usage: `scp source target`
    scp /path/to/file user@hostname:/path/to/file
