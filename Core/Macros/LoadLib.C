Bool_t LoadLib(TString libname = "libGo4UserAnalysis.so")
{
	if(TGo4AbstractInterface::Instance() == 0 || go4 != TGo4AbstractInterface::Instance()) {
		std::cout << "FATAL: Go4 gui macro executed outside Go4 GUI!! returning." << std::endl;
		return kFALSE;
	}

	std::cout << "Load \"" << libname << "\"" << std::endl;

	go4->LoadLibrary(libname);
	go4->RefreshNamesList();

	return kTRUE;
}

