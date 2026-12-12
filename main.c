#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "campaign.h"
#include "fileio.h"
#include "report.h"

/*
This program reads campaign data from csv file, calculates pacing information,
and provides an interactive menu for the users to view reports,
add campaigns, and export data in a csv.
*/

/*
Purpose: Read a line of input from the user with a prompt.
It also trims the new line character and handles empty input.

Arguments:
    -prompt: It is the message to display the user input.
    -dest:  Buffer to store the input.
    -size: Size of the buffer.

Returns: void/nothing.
*/

static void readLine(const char *prompt, char *dest, size_t size)
{
    printf("%s", prompt);
    fflush(stdout);

    if (fgets(dest, (int)size, stdin) == NULL)
    {
        dest[0] = '\0';
        return;
    }
    dest[strcspn(dest, "\r\n")] = '\0';
}

/*
Purpose: This function prompts the user for campaign details and adds it to the list.
It calculates the pace based on provided days elapsed and days in the month.

Arguments:
    -list: Pointer to the CampaignList to add the campaign to.
    -daysElapsed: Number of days that have elapsed in the month.
    -daysInMonth: Total number of days in the month.

Returns: void/nothing.
*/
void promptAnAdCampaign(CampaignList *list, int daysElapsed, int daysInMonth)
{
    Campaign c;
    memset(&c, 0, sizeof(Campaign));
    char buff[128];
    readLine("Campaign Name: ", c.name, sizeof(c.name));
    if (c.name[0] == '\0')
    {
        printf("Cancelled: Campaign name cannot be empty.\n");
        return;
    }
    readLine("Monthly Budget: ", buff, sizeof(buff));
    c.budget = atof(buff);
    readLine("Spend So Far: ", buff, sizeof(buff));
    c.spendSoFar = atof(buff);
    readLine("Yesterdays Spend: ", buff, sizeof(buff));
    c.yesterdaySpend = atof(buff);

    calcPace(&c, daysElapsed, daysInMonth);

    if (addCampaign(list, c) != 0)
    {
        fprintf(stderr, "Error: fail to add campaign.\n");
        return;
    }
    printf("Added '%s' (%s, pace %.1f%%).\n", c.name, statusLabel(c.status), c.pacePct);
}

/*
Purpose: Used to display an interactive menu for the user to view reports,
recommendations, add campaigns, or export reports.

Arguments:
    -list: Pointer to CampaignList containing campaigns.
    -Day: Current day of the month.
    -daysInMonth: Total number of days in the month.
    -outputpath: Path to export for the csv file.

Returns: void/nothing.
*/

void runInteractiveMenu(CampaignList *list, int day, int daysInMonth, const char *outputpath)
{
    const char *options[] = {
        "View budget pacing report",
        "View campaign recommendations",
        "Add a new campaign",
        "Export report to csv",
        "Exit"};

    int choiceCount = 5;
    int daysElapsed = day - 1;
    while (1)
    {
        int pick = menuChoice("Google Ads Budget Pacer - Pick An Option: ", options, choiceCount);
        switch (pick)
        {
        case 0:
            printf("\n");
            printReport(list, day, daysInMonth);
            break;
        case 1:
            printRecs(list);
            break;
        case 2:
            promptAnAdCampaign(list, daysElapsed, daysInMonth);
            break;
        case 3:
            if (writeReport(outputpath, list) == 0)
            {
                printf("report written to %s (%d campaigns)\n", outputpath, list->count);
            }
            break;
        case 4:
            return;
        }
    }
}

/*
Purpose: Handles command line arguments, initialize the CampaignList,
load campaigns from the csv file, calculates pacing,
either run in interactive mode or generate a report.

Arguments:
    -argc: Number of command line arguments.
    -argv: Array of command line argument strings.

Returns: 0 on success or 1 on invalid arguments or file/allocation errors.
*/

int main(int argc, char *argv[])
{
    int interactive = 0;
    const char *inputpath = "campaign.csv";
    const char *outputpath = "report.csv";
    int day = 16;
    int daysInMonth = 30;

    if (argc == 1)
    {

        interactive = 1;
        char buff[256];
        readLine("Type the name of your campaign file [campaign.csv]: ", buff, sizeof(buff));
        if (buff[0] != '\0')
        {
            static char custominput[256];
            snprintf(custominput, sizeof(custominput), "%s", buff);
            inputpath = custominput;
        }
        readLine("Todays day in the month [current day]: ", buff, sizeof(buff));
        if (buff[0] != '\0')
        {
            day = atoi(buff);
        }
        readLine("Days in this month [30 or 31]: ", buff, sizeof(buff));
        if (buff[0] != '\0')
        {
            daysInMonth = atoi(buff);
        }
    }

    else if (argc >= 4)
    {
        inputpath = argv[1];
        day = atoi(argv[2]);
        daysInMonth = atoi(argv[3]);
        if (argc >= 5)
        {
            if (strcmp(argv[4], "--menu") == 0)
            {
                interactive = 1;
            }
            else
            {
                outputpath = argv[4];
            }
        }
    }
    else
    {
        fprintf(stderr, "usage: %s [<campaign.csv> <day> <daysInMonth> [output.csv] [--menu]]\n", argv[0]);
        return 1;
    }

    if (daysInMonth < 28 || daysInMonth > 31)
    {
        fprintf(stderr, "error: days in month must be between 28 and 31 (received %d).\n", daysInMonth);
        return 1;
    }

    if (day < 1 || day > daysInMonth)
    {
        fprintf(stderr, "error: day must be between 1 and %d (received %d).\n", daysInMonth, day);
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

    if (list.count == 0 && !interactive)
    {
        printf("no campaigns found.\n");
        freeCampaignList(&list);
        return 0;
    }

    int daysElapsed = day - 1;

    for (Campaign *p = list.items; p < list.items + list.count; p++)
    {
        calcPace(p, daysElapsed, daysInMonth);
    }

    if (interactive)
    {
        runInteractiveMenu(&list, day, daysInMonth, outputpath);
    }
    else
    {
        printReport(&list, day, daysInMonth);

        printRecs(&list);

        if (writeReport(outputpath, &list))
        {
            freeCampaignList(&list);
            return 1;
        }
        printf("\n report written to %s (%d Campaigns) \n", outputpath, list.count);
    }
    freeCampaignList(&list);
    return 0;
}

/*

to do list for finalizing project

add a readme file - instructions for the whole thing.

colorizing some of the report.
adding more comments as required.

check memory leaks - DONE (run commands if I want to check)

check compliance against project requirements.
make sure it runs in ubuntu.


a demo video is a requirement as well
so that he can see that I got it running if it doesnt on his end.









More questions after running writing the reaadme file...

-how do you run this without using make run - it runs without make run. does take ./pacer by itself. needs executable and o file.
so if i make clean - then that doesnt run.



-if the user is running this on a different day (not on the 16th) and in a month where there is 31 days
will the program execute the math correctly - yes it does.


-possible to change the program prompt question to the following:

-"input space csv path" --> type in the name of your campaign file.
-"todays day of the month" --> Day in month:
-"days in this month" --> Days in current month:


-does a report automatically get generated as a new csv if they dont add campaigns?
-generates report it you choose the option



-so the user can actually specify the file name of the report when running it at the beginning.

*/
