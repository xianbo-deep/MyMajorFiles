###########################################################################
## Makefile generated for component 'TB3_ZeroForceDrag_Teaching'. 
## 
## Makefile     : TB3_ZeroForceDrag_Teaching.mk
## Generated on : Sat Apr 12 10:34:45 2025
## Final product: $(RELATIVE_PATH_TO_ANCHOR)/TB3_ZeroForceDrag_Teaching.elf
## Product type : executable
## 
###########################################################################

###########################################################################
## MACROS
###########################################################################

# Macro Descriptions:
# PRODUCT_NAME            Name of the system to build
# MAKEFILE                Name of this makefile

PRODUCT_NAME              = TB3_ZeroForceDrag_Teaching
MAKEFILE                  = TB3_ZeroForceDrag_Teaching.mk
MATLAB_ROOT               = C:/PROGRA~4/POLYSP~1/R2020b
MATLAB_BIN                = C:/PROGRA~4/POLYSP~1/R2020b/bin
MATLAB_ARCH_BIN           = $(MATLAB_BIN)/win64
START_DIR                 = C:/Users/ASUS/Desktop/simulink_model/TB3_Dynamic_Control/ZeroForceDrag_Teaching
SOLVER                    = 
SOLVER_OBJ                = 
CLASSIC_INTERFACE         = 0
TGT_FCN_LIB               = None
MODEL_HAS_DYNAMICALLY_LOADED_SFCNS = 0
RELATIVE_PATH_TO_ANCHOR   = ..
C_STANDARD_OPTS           = 
CPP_STANDARD_OPTS         = 

###########################################################################
## TOOLCHAIN SPECIFICATIONS
###########################################################################

# Toolchain Name:          Linaro arm64 | 6.3.1
# Supported Version(s):    
# ToolchainInfo Version:   2020b
# Specification Revision:  1.0
# 
#-------------------------------------------
# Macros assumed to be defined elsewhere
#-------------------------------------------

# TARGET_LOAD_CMD_ARGS
# TARGET_PKG_INSTALLDIR

#-----------
# MACROS
#-----------

SHELL                 = %SystemRoot%/system32/cmd.exe
CCOUTPUTFLAG          = --output_file=
LDOUTPUTFLAG          = --output_file=

TOOLCHAIN_SRCS = 
TOOLCHAIN_INCS = 
TOOLCHAIN_LIBS = -lm -lm

#------------------------
# BUILD TOOL COMMANDS
#------------------------

# Assembler: Linaro arm646.3.1 Assembler
AS_PATH = C:\ProgramData\MATLAB\SupportPackages\R2020b\toolbox\target\supportpackages\sivalley_buildtool\bin\gcc-linaro-6.3.1_aarch64-linux-gnu\bin
AS = "$(AS_PATH)/aarch64-linux-gnu-as"

# C Compiler: Linaro arm646.3.1 C Compiler
CC_PATH = C:\ProgramData\MATLAB\SupportPackages\R2020b\toolbox\target\supportpackages\sivalley_buildtool\bin\gcc-linaro-6.3.1_aarch64-linux-gnu\bin
CC = "$(CC_PATH)/aarch64-linux-gnu-gcc"

# Linker: Linaro arm646.3.1 Linker
LD_PATH = C:\ProgramData\MATLAB\SupportPackages\R2020b\toolbox\target\supportpackages\sivalley_buildtool\bin\gcc-linaro-6.3.1_aarch64-linux-gnu\bin
LD = "$(LD_PATH)/aarch64-linux-gnu-gcc"

# C++ Compiler: Linaro arm646.3.1 C++ Compiler
CPP_PATH = C:\ProgramData\MATLAB\SupportPackages\R2020b\toolbox\target\supportpackages\sivalley_buildtool\bin\gcc-linaro-6.3.1_aarch64-linux-gnu\bin
CPP = "$(CPP_PATH)/aarch64-linux-gnu-g++"

# C++ Linker: Linaro arm646.3.1 C++ Linker
CPP_LD_PATH = C:\ProgramData\MATLAB\SupportPackages\R2020b\toolbox\target\supportpackages\sivalley_buildtool\bin\gcc-linaro-6.3.1_aarch64-linux-gnu\bin
CPP_LD = "$(CPP_LD_PATH)/aarch64-linux-gnu-g++"

# Archiver: Linaro arm646.3.1 Archiver
AR_PATH = C:\ProgramData\MATLAB\SupportPackages\R2020b\toolbox\target\supportpackages\sivalley_buildtool\bin\gcc-linaro-6.3.1_aarch64-linux-gnu\bin
AR = "$(AR_PATH)/aarch64-linux-gnu-ar"

# MEX Tool: MEX Tool
MEX_PATH = $(MATLAB_ARCH_BIN)
MEX = "$(MEX_PATH)/mex"

# Download: Download
DOWNLOAD_PATH = $(TARGET_PKG_INSTALLDIR)
DOWNLOAD = "$(DOWNLOAD_PATH)/ssh_download.bat"

# Execute: Execute
EXECUTE = $(PRODUCT)

# Builder: GMAKE Utility
MAKE_PATH = %MATLAB%\bin\win64
MAKE = "$(MAKE_PATH)/gmake"


#-------------------------
# Directives/Utilities
#-------------------------

ASDEBUG             = -g
AS_OUTPUT_FLAG      = -o
CDEBUG              = -g
C_OUTPUT_FLAG       = -o
LDDEBUG             = -g
OUTPUT_FLAG         = -o
CPPDEBUG            = -g
CPP_OUTPUT_FLAG     = -o
CPPLDDEBUG          = -g
OUTPUT_FLAG         = -o
ARDEBUG             =
STATICLIB_OUTPUT_FLAG =
MEX_DEBUG           = -g
RM                  = @del /F
ECHO                = @echo
MV                  = @move
RUN                 =

#----------------------------------------
# "Faster Builds" Build Configuration
#----------------------------------------

ARFLAGS              = -ruvs
ASFLAGS              = -c \
                       $(ASFLAGS_ADDITIONAL) \
                       $(INCLUDES)
CFLAGS               = -c \
                       -MMD -MP -MF"$(@:%.o=%.dep)" -MT"$@" -I$(MATLAB_ROOT)/toolbox/cspace-rt/shared/src_ml/extern/include \
                       -O0
CPPFLAGS             = -c \
                       -MMD -MP -MF"$(@:%.o=%.dep)" -MT"$@" -I$(MATLAB_ROOT)/toolbox/cspace-rt/shared/src_ml/extern/include \
                       -O2
CPP_LDFLAGS          = -lm -lrt -lpthread -ldl
CPP_SHAREDLIB_LDFLAGS  = -shared  \
                         -lm -lrt -lpthread -ldl
DOWNLOAD_FLAGS       = $(TARGET_LOAD_CMD_ARGS) $(PRODUCT)
EXECUTE_FLAGS        =
LDFLAGS              = -lm -lrt -lpthread -ldl
MEX_CPPFLAGS         =
MEX_CPPLDFLAGS       =
MEX_CFLAGS           =
MEX_LDFLAGS          =
MAKE_FLAGS           = -f $(MAKEFILE)
SHAREDLIB_LDFLAGS    = -shared  \
                       -lm -lrt -lpthread -ldl



###########################################################################
## OUTPUT INFO
###########################################################################

PRODUCT = $(RELATIVE_PATH_TO_ANCHOR)/TB3_ZeroForceDrag_Teaching.elf
PRODUCT_TYPE = "executable"
BUILD_TYPE = "Top-Level Standalone Executable"

###########################################################################
## INCLUDE PATHS
###########################################################################

INCLUDES_BUILDINFO = -I$(START_DIR) -I$(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw -I$(MATLAB_ROOT)/extern/include -I$(MATLAB_ROOT)/simulink/include -I$(MATLAB_ROOT)/rtw/c/src -I$(MATLAB_ROOT)/rtw/c/src/ext_mode/common -I$(MATLAB_ROOT)/rtw/c/ert

INCLUDES = $(INCLUDES_BUILDINFO)

###########################################################################
## DEFINES
###########################################################################

DEFINES_BUILD_ARGS = -DCLASSIC_INTERFACE=0 -DALLOCATIONFCN=0 -DTERMFCN=1 -DONESTEPFCN=1 -DMAT_FILE=0 -DMULTI_INSTANCE_CODE=0 -DINTEGER_CODE=0 -DMT=0
DEFINES_CUSTOM = 
DEFINES_OPTS = -DTID01EQ=0
DEFINES_STANDARD = -DMODEL=TB3_ZeroForceDrag_Teaching -DNUMST=1 -DNCSTATES=0 -DHAVESTDIO -DMODEL_HAS_DYNAMICALLY_LOADED_SFCNS=0

DEFINES = $(DEFINES_BUILD_ARGS) $(DEFINES_CUSTOM) $(DEFINES_OPTS) $(DEFINES_STANDARD)

###########################################################################
## SOURCE FILES
###########################################################################

SRCS = $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/Compensate.c $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/GetAngleVelocity.c $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/InverseSolverMDH.c $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/TB3_ZeroForceDrag_Teaching.c $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/TB3_ZeroForceDrag_Teaching_data.c $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/rtGetInf.c $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/rtGetNaN.c $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/rt_nonfinite.c $(MATLAB_ROOT)/toolbox/cspace-rt/shared/src_ml/extern/src/cs_udp.c $(START_DIR)/sjdata_store_wrapper.c $(START_DIR)/datastore.c

MAIN_SRC = $(MATLAB_ROOT)/rtw/c/src/common/rt_main.c

ALL_SRCS = $(SRCS) $(MAIN_SRC)

###########################################################################
## OBJECTS
###########################################################################

OBJS = Compensate.c.o GetAngleVelocity.c.o InverseSolverMDH.c.o TB3_ZeroForceDrag_Teaching.c.o TB3_ZeroForceDrag_Teaching_data.c.o rtGetInf.c.o rtGetNaN.c.o rt_nonfinite.c.o cs_udp.c.o sjdata_store_wrapper.c.o datastore.c.o

MAIN_OBJ = rt_main.c.o

ALL_OBJS = $(OBJS) $(MAIN_OBJ)

###########################################################################
## PREBUILT OBJECT FILES
###########################################################################

PREBUILT_OBJS = 

###########################################################################
## LIBRARIES
###########################################################################

LIBS = 

###########################################################################
## SYSTEM LIBRARIES
###########################################################################

SYSTEM_LIBS = 

###########################################################################
## ADDITIONAL TOOLCHAIN FLAGS
###########################################################################

#---------------
# C Compiler
#---------------

CFLAGS_BASIC = $(DEFINES) $(INCLUDES)

CFLAGS += $(CFLAGS_BASIC)

#-----------------
# C++ Compiler
#-----------------

CPPFLAGS_BASIC = $(DEFINES) $(INCLUDES)

CPPFLAGS += $(CPPFLAGS_BASIC)

###########################################################################
## INLINED COMMANDS
###########################################################################


ALL_DEPS:=$(patsubst %.o,%.dep,$(ALL_OBJS))
all:




-include $(ALL_DEPS)


###########################################################################
## PHONY TARGETS
###########################################################################

.PHONY : all build buildobj clean info prebuild download execute


all : build
	@echo "### Successfully generated all binary outputs."


build : prebuild $(PRODUCT)


buildobj : prebuild $(OBJS) $(PREBUILT_OBJS)
	@echo "### Successfully generated all binary outputs."


prebuild : 


download : $(PRODUCT)
	@echo "### Invoking postbuild tool "Download" ..."
	$(DOWNLOAD) $(DOWNLOAD_FLAGS)
	@echo "### Done invoking postbuild tool."


execute : download
	@echo "### Invoking postbuild tool "Execute" ..."
	$(EXECUTE) $(EXECUTE_FLAGS)
	@echo "### Done invoking postbuild tool."


###########################################################################
## FINAL TARGET
###########################################################################

#-------------------------------------------
# Create a standalone executable            
#-------------------------------------------

$(PRODUCT) : $(OBJS) $(PREBUILT_OBJS) $(MAIN_OBJ)
	@echo "### Creating standalone executable "$(PRODUCT)" ..."
	$(LD) $(LDFLAGS) -o $(PRODUCT) $(OBJS) $(MAIN_OBJ) $(SYSTEM_LIBS) $(TOOLCHAIN_LIBS)
	@echo "### Created: $(PRODUCT)"


###########################################################################
## INTERMEDIATE TARGETS
###########################################################################

#---------------------
# SOURCE-TO-OBJECT
#---------------------

%.c.o : %.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.s.o : %.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.pp.o : %.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.c.o : $(RELATIVE_PATH_TO_ANCHOR)/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.s.o : $(RELATIVE_PATH_TO_ANCHOR)/%.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.pp.o : $(RELATIVE_PATH_TO_ANCHOR)/%.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.c.o : D:/work/workspace/XinSong/TB3/TB3_Dynamic_Control/TB3_Dynamic_Control/ZeroForceDrag_Teaching/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.s.o : D:/work/workspace/XinSong/TB3/TB3_Dynamic_Control/TB3_Dynamic_Control/ZeroForceDrag_Teaching/%.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.pp.o : D:/work/workspace/XinSong/TB3/TB3_Dynamic_Control/TB3_Dynamic_Control/ZeroForceDrag_Teaching/%.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.c.o : $(START_DIR)/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.s.o : $(START_DIR)/%.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.pp.o : $(START_DIR)/%.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.c.o : $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.s.o : $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/%.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.pp.o : $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/%.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.c.o : $(MATLAB_ROOT)/toolbox/cspace-rt/shared/src_ml/extern/src/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.s.o : $(MATLAB_ROOT)/toolbox/cspace-rt/shared/src_ml/extern/src/%.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.pp.o : $(MATLAB_ROOT)/toolbox/cspace-rt/shared/src_ml/extern/src/%.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.c.o : $(MATLAB_ROOT)/rtw/c/src/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.s.o : $(MATLAB_ROOT)/rtw/c/src/%.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.pp.o : $(MATLAB_ROOT)/rtw/c/src/%.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.c.o : $(MATLAB_ROOT)/simulink/src/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.s.o : $(MATLAB_ROOT)/simulink/src/%.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.pp.o : $(MATLAB_ROOT)/simulink/src/%.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


Compensate.c.o : $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/Compensate.c
	$(CC) $(CFLAGS) -o "$@" "$<"


GetAngleVelocity.c.o : $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/GetAngleVelocity.c
	$(CC) $(CFLAGS) -o "$@" "$<"


InverseSolverMDH.c.o : $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/InverseSolverMDH.c
	$(CC) $(CFLAGS) -o "$@" "$<"


TB3_ZeroForceDrag_Teaching.c.o : $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/TB3_ZeroForceDrag_Teaching.c
	$(CC) $(CFLAGS) -o "$@" "$<"


TB3_ZeroForceDrag_Teaching_data.c.o : $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/TB3_ZeroForceDrag_Teaching_data.c
	$(CC) $(CFLAGS) -o "$@" "$<"


rtGetInf.c.o : $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/rtGetInf.c
	$(CC) $(CFLAGS) -o "$@" "$<"


rtGetNaN.c.o : $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/rtGetNaN.c
	$(CC) $(CFLAGS) -o "$@" "$<"


rt_nonfinite.c.o : $(START_DIR)/TB3_ZeroForceDrag_Teaching_ert_rtw/rt_nonfinite.c
	$(CC) $(CFLAGS) -o "$@" "$<"


cs_udp.c.o : $(MATLAB_ROOT)/toolbox/cspace-rt/shared/src_ml/extern/src/cs_udp.c
	$(CC) $(CFLAGS) -o "$@" "$<"


rt_main.c.o : $(MATLAB_ROOT)/rtw/c/src/common/rt_main.c
	$(CC) $(CFLAGS) -o "$@" "$<"


sjdata_store_wrapper.c.o : $(START_DIR)/sjdata_store_wrapper.c
	$(CC) $(CFLAGS) -o "$@" "$<"


datastore.c.o : $(START_DIR)/datastore.c
	$(CC) $(CFLAGS) -o "$@" "$<"


###########################################################################
## DEPENDENCIES
###########################################################################

$(ALL_OBJS) : rtw_proj.tmw $(MAKEFILE)


###########################################################################
## MISCELLANEOUS TARGETS
###########################################################################

info : 
	@echo "### PRODUCT = $(PRODUCT)"
	@echo "### PRODUCT_TYPE = $(PRODUCT_TYPE)"
	@echo "### BUILD_TYPE = $(BUILD_TYPE)"
	@echo "### INCLUDES = $(INCLUDES)"
	@echo "### DEFINES = $(DEFINES)"
	@echo "### ALL_SRCS = $(ALL_SRCS)"
	@echo "### ALL_OBJS = $(ALL_OBJS)"
	@echo "### LIBS = $(LIBS)"
	@echo "### MODELREF_LIBS = $(MODELREF_LIBS)"
	@echo "### SYSTEM_LIBS = $(SYSTEM_LIBS)"
	@echo "### TOOLCHAIN_LIBS = $(TOOLCHAIN_LIBS)"
	@echo "### ASFLAGS = $(ASFLAGS)"
	@echo "### CFLAGS = $(CFLAGS)"
	@echo "### LDFLAGS = $(LDFLAGS)"
	@echo "### SHAREDLIB_LDFLAGS = $(SHAREDLIB_LDFLAGS)"
	@echo "### CPPFLAGS = $(CPPFLAGS)"
	@echo "### CPP_LDFLAGS = $(CPP_LDFLAGS)"
	@echo "### CPP_SHAREDLIB_LDFLAGS = $(CPP_SHAREDLIB_LDFLAGS)"
	@echo "### ARFLAGS = $(ARFLAGS)"
	@echo "### MEX_CFLAGS = $(MEX_CFLAGS)"
	@echo "### MEX_CPPFLAGS = $(MEX_CPPFLAGS)"
	@echo "### MEX_LDFLAGS = $(MEX_LDFLAGS)"
	@echo "### MEX_CPPLDFLAGS = $(MEX_CPPLDFLAGS)"
	@echo "### DOWNLOAD_FLAGS = $(DOWNLOAD_FLAGS)"
	@echo "### EXECUTE_FLAGS = $(EXECUTE_FLAGS)"
	@echo "### MAKE_FLAGS = $(MAKE_FLAGS)"


clean : 
	$(ECHO) "### Deleting all derived files..."
	$(RM) $(subst /,\,$(PRODUCT))
	$(RM) $(subst /,\,$(ALL_OBJS))
	$(RM) *.c.dep
	$(RM) *.cpp.dep
	$(RM) *.s.dep
	$(ECHO) "### Deleted all derived files."


