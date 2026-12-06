#include <stdio.h>
#include <stdlib.h>

#include "campaign.h"
#include "fileio.h"
#include "report.h"

// create ONE campaign on the stack with Brand Search's numbers - DONE

/*

- write calcPace().

- it must write every result through the pointer (c-> expectedSpend = ...)
- it returns nothing.

where does the function calcPass go?
what does the function do?

*/

int main(int argc, char *argv[])
{
    // account for the arguments
    if (argc > 4)
    {
        fprintf(stderr, "usage: %s <campaigns.csv> <day> <daysinmonth> <output.csv>", argv[0]);
        return 1;
    }
    char *inputpath = argv[1];
    int day = atoi(argv[2]);
    int daysInMonth = atoi(argv[3]);
    char *outputpath = (argc >= 5) ? argv[4] : "report.csv";

    // validate days in month
    if (daysInMonth < 28 || daysInMonth > 31)
    {
        fprintf(stderr, "error: days in month must be between 28 and 31 (received %d).\n", daysInMonth);
        return 1;
    }

    if (day < 1 || day > daysInMonth)
    {
        fprintf(stderr, "error: day must be between 1 and %d (recevied %d).\n", daysInMonth, day);
        return 1;
    }
    CampaignList list;

    if (initList(&list, 4) != 0)
    {
        fprintf(stderr, "error: fail to initialize campaign list.\n");
        return 1;
    }

    if (loadCampaigns(inputpath, &list) != 0)
    {
        freeCampaignList(&list);
        return 1;
    }

    if (list.count == 0)
    {
        printf("no campaigns found.\n");
        freeCampaignList(&list);
        return 0;
    }

    int daysElapsed = day - 1;
    for (Campaign *p = list.items; p < list.items; p++)
    {
        calcPace(p, daysElapsed, daysInMonth);
    }
    printReport(&list, day, daysInMonth);

    printRecs(&list);

    if (writeReport(outputpath, &list))
    {
        freeCampaignList(&list);
        return 1;
    }
    printf("\n report written to %s (%d Campaigns) \n", outputpath, list.count);
    freeCampaignList(&list);
    return 0;
}
