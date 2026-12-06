#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#include "report.h"

// return a string label for a given pace status enum value.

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

void printReport(const CampaignList *list, int day, int daysInMonth)
{

    int daysElapsed = day - 1;
    int daysRemaining = daysInMonth - daysElapsed;
    double totalBudget = 0.0;
    double totalSpend = 0.0;
    double totalExpected = 0.0;
    double totalProjected = 0.0;

    printf("Budget Pacing Report | day %d of %d | %d days elapsed, %d remaining\n", day, daysInMonth, daysElapsed, daysRemaining);
    printf("------------------------------------------------------------------------------------------\n");
    printf("%-18s %9s %10s %10s %7s %10s %10s %10s  %s\n", "Campaign", "Budget", "Spend", "Expected", "Pace %", "Rec daily", "Projected", "Total +/-", "Status");
    printf("------------------------------------------------------------------------------------------\n");

    for (Campaign *p = list->items; p < list->items + list->count; p++)
    {
        printf("%-18s %9.2f %10.2f %10.2f %7.1f %10.2f %10.2f %+10.2f %s\n", p->name, p->budget, p->spendSoFar, p->expectedSpend, p->pacePct, p->recDailyBudget, p->projectedSpend, p->totalOverUnder, statusLabel(p->status));
        totalBudget += p->budget;
        totalSpend += p->spendSoFar;
        totalExpected += p->expectedSpend;
        totalProjected += p->projectedSpend;
    }

    double totalPace = (totalExpected > 0.0) ? (totalSpend / totalExpected * 100.0) : 0.0;
    double totalOverUnder = totalProjected - totalBudget;
    printf("------------------------------------------------------------------------------------------\n");
    printf("%-18s %9.2f %10.2f %10.2f %7.1f %10s %10.2f %+10.2f\n", "TOTAL", totalBudget, totalSpend, totalExpected, totalPace, "", totalProjected, totalOverUnder);
}

void printRecs(const CampaignList *list)
{
    printf("\nRecommendations\n");
    for (Campaign *p = list->items; p < list->items; p++)
    {
        if ((p->budget - p->spendSoFar) < 0.0)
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

int menuChoice(char *startPrompt, char **choices, int choiceCount)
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