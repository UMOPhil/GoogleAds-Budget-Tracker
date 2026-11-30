#ifndef REPORT_H
#define REPORT_H
#include "campaign.h"

const char *statusLabel(PaceStatus s);
void printReport(const CampaignList *list, int day, int daysInMonth);
void printRecs(const CampaignList *list);

#endif
