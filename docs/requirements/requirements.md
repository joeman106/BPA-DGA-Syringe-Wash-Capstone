# Core Project Requirements

This document contains the broad core requirements for the BPA-DGA Syringe Wash Capstone Project.

---

### REQ-001 Automate Steps of Existing DGA Syringe Wash Protocol

**Description:**

The current DGA syringe wash system is near-fully manual and consists of the following steps:

1) Hand-draining excess transformer oil into a sink or designated container
2) Racking dirty syringes
3) Submerging dirty syringe rack in a bath of ISOPREP solvent
4) Optionally performing a second submersion pass based off of dirtiness of syringes
5) Removing syringe rack from ISOPREP bath and allowing the solvent to evaporate under a
fumehood
6) Placing the syringes in an industrial dishwasher to run a cycle
7) Placing the syringes in an industrial lab-safe oven to dry remaining solvent.


This project aims to ultimately automate steps 1-5 of this process, creating a system
where the syringes just need to be racked and placed inside the system, and automatically
drained, submerged in solvent, rinsed, and optionally a second pass performed. The solvent
will then be fully drained and the syringes able to be taken out to perform the final steps
of the wash.

---

### REQ-002 Local GUI Interface Showing System Performance and Allowing User Input

**Description:**

The self-contained DGA syringe wash system must contain a GUI for system output to be easily
viewable by BPA employees. The interface should also allow for user input in order to modify
certain system variables as needed for wash cycles, with the goal of increasing flexibility of
the system and tuning for different wash variables as needed.

This GUI will take the form of a display directly connected to the broader wash system. Ideally,
user input should be accepted through a controller linked with the display or a touchscreen on the
display itself, if available. 

A possible future extension of this requirement is a remote display, displaying system wash information
on a monitor that also contains information about other systems in the BPA chemistry lab, with the ultimate
goal being an easy interface with a future centralized lab system displaying all data.

Some desired features of the GUI by BPA include occasional maintenance prompts for things such as replacing
solvent based off of solvent discoloration, wash cycles, time since the last solvent change, or some combination
of all of these. These prompts will have the ability of being delayed temporarily as they come up, but they should
persist and only be explicitly clearable by system users when the proper maintenance has been performed.

### REQ-003 Redundant Safety Systems and Maintenance Prompts

**Description:**

The wash system uses a flammable, volatile solvent called ISOPREP for washes. This requires strict adherance to
safety protocols and regular maintenance of any automated wash system to ensure proper safety conditions for 
employees are met.

This goal will mainly be met with mechanical safety fallbacks, such as default-closed valves being used for
solvent pumping that will close automatically in the event of a power outage, and metallic pumps resistant
to solvent corrosion that will not build up any static electricity. Secondary safety implementations will
be addressed with regular, prompted maintenance of machine components. These will be based off of multiple
data points and prompted as needed, for example solvent replacement will be prompted when either the solvent
reaches a certain level of discoloration as measured by an optical sensor, or when a certain amount of time/
wash cycles have passed.

The information regarding system usage should be readily available as well through the GUI so employees can
easily see how much usage a component has seen since the last replacement. 

---

### REQ-004 Software Design Documentation

**Description:**

All software created for this project is required to be well-documented through both comments and full
design documents for files when needed. Documentation should explain the purpose of each software file
comprehensively, including important variables and their values, function purposes where applicable, or
dependency explanations when needed.

This project may be picked up by future students, so well-documented code allows new students to pick up
quickly where the project is left off.

---