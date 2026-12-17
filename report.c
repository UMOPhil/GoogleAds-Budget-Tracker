#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <unistd.h>
#include <errno.h>

#include "report.h"

/*
This file contains functions to generate budget pacing reports for campaigns,
including totals and pacing information. It also provides recommendations
based on the status of each campaign.
*/

/*
Purpose: Creates a string label to represent for a given PaceStatus enum value.
It is used to display the pacing status of Campaigns in reports and recommendations.

Arguments:
     -s: The PacingStatus enum value to get the label for.

Returns: A string label for a given PaceStatus enum value.
*/
const char *statusLabel(PaceStatus s)
{
    switch (s)
    {
    case UNDER:
        return "UNDER";
    case ON_PACE:
        return "ON PACE";
    case OVER:
        return "OVER";
    default:
        return "UKNOWN";
    }
}

// setup terminal to use colors.
// will return plain text label for placing status.
// will return a string label for a given pace status.

/*
Purpose: Used to print a color capable terminal.

Arguments:
    -void: nothing.

Returns: 1 if stdout is a color-capable terminal.
Otherwise returns NO_COLOR.
*/
static int useColor(void)
{

    const char *term = getenv("TERM");
    return isatty(STDOUT_FILENO) && term != NULL && strcmp(term, "dumb") != 0 && getenv("NO_COLOR") == NULL;
}

/*
Purpose: This function is used to check the status of the color printed in the terminal.

Arguments:
    -s: The PaceStatus enum value to get the label for.
    -color: Used to ANSI color codes, 0 for plain text.

Returns: Returns an ANSI escape sequence for the status s,
or an empty string if disabled.
*/
static const char *statusColor(PaceStatus s, int color)
{

    if (!color)
    {
        return "";
    }
    switch (s)
    {

    case OVER:
        return "\033[31m"; // red

    case UNDER:
        return "\033[33m"; // yellow

    case ON_PACE:
        return "\033[32m"; // green

    default:
        return "";
    }
}

/*
Purpose: Print the report for the list and the supply date, including totals.

Arguments:
    -list: The list of campaigns to report on.
    -day: The current day of the month.
    -daysInMonth: The total number of days in the month.

Returns: void/nothing.
*/
void printReport(const CampaignList *list, int day, int daysInMonth)
{

    int daysElapsed = day - 1;
    int daysRemaining = daysInMonth - daysElapsed;
    int color = useColor();
    const char *reset = color ? "\033[0m" : "";

    double totalBudget = 0.0;
    double totalSpend = 0.0;
    double totalExpected = 0.0;
    double totalProjected = 0.0;

    printf("Budget Pacing Report | day %d of %d | %d days elapsed, %d remaining\n", day, daysInMonth, daysElapsed, daysRemaining);
    printf("----------------------------------------------------------------------------------------\n");
    printf("%-18s %10s %7s %10s %10s %10s %10s %s\n", "Campaign", "Expected", "Pace %", "Rec daily", "Projected", "Total +/-", "Daily +/-", "Status");
    printf("----------------------------------------------------------------------------------------\n");

    for (Campaign *p = list->items; p < list->items + list->count; p++)
    {
        printf("%-18s %10.2f %7.1f %10.2f %10.2f %+10.2f %+10.2f %s%s%s\n",
               p->name, p->expectedSpend, p->pacePct, p->recDailyBudget, p->projectedSpend, p->totalOverUnder, p->dailyOverUnder, statusColor(p->status, color), statusLabel(p->status), reset);
        totalBudget += p->budget;
        totalSpend += p->spendSoFar;
        totalExpected += p->expectedSpend;
        totalProjected += p->projectedSpend;
    }

    double totalPace = (totalExpected > 0.0) ? (totalSpend / totalExpected * 100.0) : 0.0;
    double totalOverUnder = totalProjected - totalBudget;
    printf("----------------------------------------------------------------------------------------\n");
    printf("%-18s %10.2f %7.1f %10s %10.2f %+10.2f\n", "TOTAL", totalExpected, totalPace, "", totalProjected, totalOverUnder);
}

/*
Purpose: Print out the recommendations for each campaign in the list.

Arguments:
    -list: The list of campaigns to generate recommendations for.

Returns: void/nothing.
*/
void printRecs(const CampaignList *list)
{
    printf("\nRecommendations\n");
    for (Campaign *p = list->items; p < list->items + list->count; p++)
    {
        if ((p->budget - p->spendSoFar) <= 0.0)
        {
            printf("- %s: monthly budget already spent. Pause or set daily budget to $0.00.\n", p->name);
        }
        else if (p->status == OVER)
        {
            printf("- %s: overspending. Cut daily budget by $%.2f to $%.2f/day.\n", p->name, fabs(p->dailyOverUnder), p->recDailyBudget);
        }
        else if (p->status == UNDER)
        {
            printf("- %s: underspending. Raise daily budget by $%.2f to $%.2f/day.\n", p->name, fabs(p->dailyOverUnder), p->recDailyBudget);
        }
        else
        {
            printf("- %s: On Pace. keep daily budget near $%.2f/day.\n", p->name, p->recDailyBudget);
        }
    }
}

/*
Purpose: Implement a menu like the one live coded in class.
This menu was adapted from the example code to give the user interactive options.

Arguments:
    -startPrompt: The message to display before the options.
    -choices: Array of option strings to display.
    -choiceCount: Number of options in the choices array.

Returns: The zero based index of selected options
or choiceCount - 1 on EOF.
*/
int menuChoice(const char *startPrompt, const char *const *choices, int choiceCount)
{
    char buffer[500];

    printf("\n%s\n", startPrompt);

    while (1)
    {
        for (int i = 0; i < choiceCount; i++)
            printf("\t%d. %s\n", i + 1, choices[i]);
        printf(":");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            return choiceCount - 1;
        }
        if (strchr(buffer, '\n') == NULL)
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
        }
        int userPick = atoi(buffer);
        // if they pick a valid choice
        if (userPick > 0 && userPick <= choiceCount)
        {
            // return index of what they typed in
            return userPick - 1;
        }
        int strLength = strlen(buffer);
        if (strLength > 0)
        {
            char *ptr = buffer + strLength - 1;
            while (ptr >= buffer && isspace(*ptr))
                ptr--;
            *(ptr + 1) = '\0';
        }
        printf(" '%s' is an invalid option. \n\n", buffer);
    }
}