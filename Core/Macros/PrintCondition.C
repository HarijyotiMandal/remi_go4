
void PrintCondition(const char * name)
{
	TGo4Condition * cond = dynamic_cast<TGo4Condition*> (TGo4Analysis::Instance()->GetAnalysisCondition(name));
	if (cond) {
		cond->PrintCondition();
	}
}


