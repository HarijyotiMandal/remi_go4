ifndef GO4SYS
GO4SYS = $(shell go4-config --go4sys)
endif

include $(GO4SYS)/Makefile.config

# Switching Debug mode on, If you want to have optimized code instead of debug option, comment the following line
DOOPTIMIZATION = false

# Enter additional libraries needed for this project
USER_LIB_DEP     = $(ROOTLIBPATH)/libFFTW.$(DllSuf)

## normally should be like this for every module, but can be specific

ifdef GO4PACKAGE
EXUSERSRC_DIR         =.
else
EXUSERSRC_DIR         =.
endif

BINARIES_DIR	=Binaries

EXUSERSRC_LINKDEF_DIR     =$(EXUSERSRC_DIR)/Core/LinkDef
EXUSERSRC_LINKDEF     =$(EXUSERSRC_LINKDEF_DIR)/Go4UserAnalysisLinkDef.$(HedSuf)
EXUSERSRC_LINKDEF_OPEN =$(EXUSERSRC_LINKDEF_DIR)/LinkDef.Opening
EXUSERSRC_LINKDEF_CLOSE =$(EXUSERSRC_LINKDEF_DIR)/LinkDef.Closing
EXUSERSRC_LIBNAME     =$(GO4_USERLIBNAME)


## must be similar for every module

EXUSERSRC_DICT        = $(EXUSERSRC_DIR)/$(DICT_PREFIX)Remi
EXUSERSRC_DH          = $(EXUSERSRC_DICT).$(HedSuf)
EXUSERSRC_DS          = $(EXUSERSRC_DICT).$(SrcSuf)
EXUSERSRC_DO          = $(EXUSERSRC_DICT).$(ObjSuf)

EXUSERSRC_H           = $(filter-out $(EXUSERSRC_DH) $(EXUSERSRC_LINKDEF), $(wildcard $(EXUSERSRC_DIR)/*.$(HedSuf) ) $(wildcard $(EXUSERSRC_DIR)/*/*.$(HedSuf) ) $(wildcard $(EXUSERSRC_DIR)/*/*/*.$(HedSuf) ) $(wildcard $(EXUSERSRC_DIR)/*/*/*/*.$(HedSuf) )  )
EXUSERSRC_S           = $(filter-out $(EXUSERSRC_DS), $(wildcard $(EXUSERSRC_DIR)/*.$(SrcSuf)) $(wildcard $(EXUSERSRC_DIR)/*/*.$(SrcSuf)) $(wildcard $(EXUSERSRC_DIR)/*/*/*.$(SrcSuf)) $(wildcard $(EXUSERSRC_DIR)/*/*/*/*.$(SrcSuf)) )
EXUSERSRC_O           =$(addsuffix .$(ObjSuf),$(subst $(EXUSERSRC_DIR),$(BINARIES_DIR), $(basename $(EXUSERSRC_S) ) )  )
EXUSERSRC_O_DIRS      =$(sort $(dir $(EXUSERSRC_O) ) )


EXUSERSRC_DEP         =$(EXUSERSRC_O:.$(ObjSuf)=.$(DepSuf))
EXUSERSRC_DDEP        =  $(EXUSERSRC_DO:.$(ObjSuf)=.$(DepSuf))

EXUSERSRC_LIB         =  $(EXUSERSRC_DIR)/$(EXUSERSRC_LIBNAME).$(DllSuf)

# used in the main Makefile

EXAMPDEPENDENCS    += $(EXUSERSRC_DEP) $(EXUSERSRC_DDEP)

ifdef DOPACKAGE
DISTRFILES         += $(EXUSERSRC_S) $(EXUSERSRC_H) $(EXUSERSRC_LINKDEF)
DISTRFILES         += $(EXUSERSRC_DIR)/Readme.txt
DISTRFILES         += $(EXUSERSRC_DIR)/befoil50.scf $(EXUSERSRC_DIR)/tafoil50.scf
endif

##### local rules #####

all::   $(EXUSERSRC_LIB)

$(EXUSERSRC_LIB):$(EXUSERSRC_O_DIRS) $(EXUSERSRC_DEP) $(EXUSERSRC_O) $(EXUSERSRC_DO)
	@$(MakeLibrary) $(EXUSERSRC_LIBNAME) "$(EXUSERSRC_O) $(EXUSERSRC_DO)" $(EXUSERSRC_DIR) $(EXUSERSRC_LINKDEF) "$(ANAL_LIB_DEP) $(USER_LIB_DEP)"
	
$(EXUSERSRC_O):$(dir $@) $(subst .$(ObjSuf),.$(SrcSuf),$(subst $(BINARIES_DIR),$(EXUSERSRC_DIR),$@))
	$(CXX) -c $(subst .$(ObjSuf),.$(SrcSuf),$(subst $(BINARIES_DIR),$(EXUSERSRC_DIR),$@)) $(OPTFLAGS) $(CXXFLAGS) -o $@

$(EXUSERSRC_DEP):$(dir $@) $(subst .$(DepSuf),.$(SrcSuf),$(subst $(BINARIES_DIR),$(EXUSERSRC_DIR),$@))
	@echo "Generate dependency $@ ... "
	@$(MakeDepend) $@ "$(CXXFLAGS)" $(subst .$(DepSuf),.$(SrcSuf),$(subst $(BINARIES_DIR),$(EXUSERSRC_DIR),$@)) > $@

$(EXUSERSRC_O_DIRS):$(dir $@)
	@echo "Creating directory $@ ..."
	@mkdir $@

$(EXUSERSRC_DS): $(EXUSERSRC_H)  $(EXUSERSRC_LINKDEF)
	@$(ROOTCINTGO4) $(EXUSERSRC_H) $(EXUSERSRC_LINKDEF)

$(EXUSERSRC_LINKDEF): $(EXUSERSRC_H)
	@echo "Generating LinkDef file $@ ..."
	@cp $(EXUSERSRC_LINKDEF_OPEN) $@
	@echo "$(strip $(foreach FILE,$(EXUSERSRC_H),\n#pragma link C++ defined_in \"$(FILE)\";))" >> $@
	@cat $(EXUSERSRC_LINKDEF_CLOSE) >> $@
	
clean-bin::
	rm -f $(EXUSERSRC_O) $(EXUSERSRC_DO)
	rm -f $(EXUSERSRC_DEP) $(EXUSERSRC_DDEP) $(EXUSERSRC_DS) $(EXUSERSRC_DH)

clean:: clean-bin
	$(CleanLib) $(EXUSERSRC_LIBNAME) $(EXUSERSRC_DIR)

# include $(GO4SYS)/Makefile.rules
