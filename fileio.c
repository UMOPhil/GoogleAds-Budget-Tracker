#include <stdio.h>
#include <string.h>

#include "fileio.h"
#include "report.h"

/*
This file contains functions for reading campaign data from a csv file,
and writing reports to a csv file. It includes functions to load campaigns
into a CampaignList and to write the campaign report to a specified file.
*/

/*
Purpose: Read campaigns from csv file into the provided CampaignList.

Arguments:
    -path: The path to the csv file to read.
    -list: Pointer to the CampaignList to populate with campaigns.

Returns: 0 on success, 1 on failure.
*/
int loadCampaigns(const char *path, CampaignList *list)
{

    FILE *fp = fopen(path, "r");
    if (fp == NULL)
    {
        fprintf(stderr, "error: couldnt open '%s' for reading.\n", path);
        return 1;
    }

    char line[256];

    if (fgets(line, sizeof(line), fp) == NULL) // skips header row.
    {
        fclose(fp);
        return 0;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (line[0] == '\n' || line[0] == '\r' || line[0] == '\0') // skips blank lines.
        {
            continue;
        }

        Campaign c;
        memset(&c, 0, sizeof(Campaign));

        int parsed = sscanf(line, " %63[^,],%lf,%lf,%lf", c.name, &c.budget, &c.spendSoFar, &c.yesterdaySpend);

        if (parsed != 4)
        {
            fprintf(stderr, "Warning: skipping invalid row: %s", line);
            continue;
        }

        if (addCampaign(list, c) != 0)
        {
            fprintf(stderr, "Error: memory allocation failed while loading campaigns.\n");
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}


/*
Purpose: Writes the campaign report to a csv file.

Arguments:
    -path: Path to the csv file to write.
    -list: Pointer to the campaignList containing campaigns to write.

Returns: 0 on success, 1 on failure.
*/
int writeReport(const char *path, const CampaignList *list)
{
    FILE *fp = fopen(path, "w");
    if (fp == NULL)
    {
        fprintf(stderr, "Error: couldnt open '%s' for writing.\n", path);
        return 1;
    }

    fprintf(fp, "name, budget, spend, expected, pace_pct, rec_daily, projected, "
                "totalOverUnder, dailyOverUnder, status\n");

    for (Campaign *p = list->items; p < list->items + list->count; p++)
    {
        fprintf(fp, "%s, %.2f, %.2f, %.2f, %.1f, %.2f, %.2f, %.2f, %.2f, %s\n",
                p->name, p->budget, p->spendSoFar, p->expectedSpend, p->pacePct, p->recDailyBudget, p->projectedSpend, p->totalOverUnder, p->dailyOverUnder, statusLabel(p->status));
    }

    fclose(fp);
    return 0;
}
