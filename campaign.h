#ifndef CAMPAIGN_H
#define CAMPAIGN_H

// struct

typedef enum
{
    UNDER,
    ON_PACE,
    OVER
} PaceStatus;

// struct

typedef struct
{
    char name[64];
    double budget, spendSoFar, yesterdaySpend;     /* from CSV */
    double expectedSpend, pacePct, projectedSpend; /* calculated */
    double recDailyBudget, dailyOverUnder, totalOverUnder;
    PaceStatus status;
} Campaign;

typedef struct
{
    Campaign *items;
    int count;
    int capacity;
} CampaignList;

int initList(CampaignList *list, int startCapacity);

int addCampaign(CampaignList *list, Campaign c);

void calcPace(Campaign *c, int daysElapsed, int daysInMonth);

void freeCampaignList(CampaignList *list);

int loadCampaigns(const char *path, CampaignList *list);

int writeReport(const char *path, const CampaignList *list);

const char *statusLabel(PaceStatus s);

void printReport(const CampaignList *list, int day, int daysInMonth);

void printRecs(const CampaignList *list);

// define PaceStatus, Campaign, and CampaignList in campaign.h

void paceStatus();

#endif