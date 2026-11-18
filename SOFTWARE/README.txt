This readme is incomplete. See ClaudeNotes.txt for now




SETUP FOR WINDOWS SIMULATION
Get:
	1.) VSCode
	2.) VSCode Platformio extension
	3.) EEZ Studio

BUILD AND RUN (WINDOWS SIMULATION)
A.) For simple build and run
	Double click run.bat 

B.) For full debugging
	In VSCode, click on the Run and Debug side panel.
	Make sure option next to the green arrow is "Debug simulator", not PIO Debug
	Click the arrow



SOFTWARE LAYOUT
platformio.ini = build targets (env:native = Windows simulator)
main.cpp = entry point
app/ = wash cycle state machine (hardware-independent)
gui/ = LVGL config, EEZ Studio project file and output
hardware_interfaces/ = hardware interfaces: pumps, valves, sensors

WORKFLOW
Screen layout editing -> Use EEZ Studio for editing the gui layout. 
	Make edits in EEZ, then dump code to gui/EEZOutput folder with the "Build" button
	The project file is in gui/SyringeWashGUI 

