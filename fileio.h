#ifndef FILEIO_H
#define FILEIO_H

#include "campaign.h"

int loadCampaigns(const char *path, CampaignList *list);
int writeReport(const char *path, const CampaignList *list);

#endif