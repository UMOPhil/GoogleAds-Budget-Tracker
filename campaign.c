#include <stdio.h>
#include <stdlib.h>
#include "campaign.h"

/*

Campaign management functions. This file contains functions for initializing,
adding, managing campaigns in CampaignList. It also includes functions
for calculating the pacing of campaigns based on elapsed days,
and total days in the month.

*/

/*
Purpose: Initialize CampaignList with a given starting capacity.

Arguments:
    -list: pointer to the CampaignList to initialize.
    -startCapacity: initial number of slots to allocate for campaigns.

Returns: 0 on success, 1 on failure.
*/

int initList(CampaignList *list, int startCapacity)
{
    if (list == NULL || startCapacity <= 0)
    {
        return 1;
    }

    list->items = (Campaign *)malloc((size_t)startCapacity * sizeof(Campaign));

    if (list->items == NULL)
    {
        list->count = 0;
        list->capacity = 0;
        return 1;
    }
    list->count = 0;
    list->capacity = startCapacity;
    return 0;
}

/*
Purpose: Add a campaign to the list.

Arguments:
    -list: pointer to the campaign to add to.
    -c: the campaignt to be added to.

Returns: 0 on success, 1 on failure.
*/
int addCampaign(CampaignList *list, Campaign c)
{
    if (list == NULL)
    {
        return 1;
    }
    if (list->count == list->capacity)
    {
        // simplified version of if statement
        int newCapacity = (list->capacity > 0) ? list->capacity * 2 : 4;
        Campaign *temp = (Campaign *)realloc(list->items, (size_t)newCapacity * sizeof(Campaign));
        if (temp == NULL)
        {
            return 1;
        }
        list->items = temp;
        list->capacity = newCapacity;
    }
    list->items[list->count] = c;
    list->count++;
    return 0;
}

/*
Purpose: calculate the pace of a campaign based on elapsed days & the days in a month.

Arguments:
    -c: pointer to the campaign to calculate pace for.
    -daysElapsed: number of days that have elapsed in the month.
    -daysInMonth: total number of days in the month.

Returns: void/nothing.
*/

void calcPace(Campaign *c, int daysElapsed, int daysInMonth)
{
    int daysRemaining = daysInMonth - daysElapsed;
    if (daysInMonth > 0)
    {
        c->expectedSpend = c->budget * daysElapsed / daysInMonth;
    }
    else
    {
        c->expectedSpend = 0.0;
    }
    if (c->expectedSpend > 0.0)
    {
        c->pacePct = (c->spendSoFar / c->expectedSpend) * 100;
    }
    else
    {
        c->pacePct = 0.0;
    }
    if (daysRemaining > 0 && (c->budget - c->spendSoFar) > 0.0)
    {
        c->recDailyBudget = (c->budget - c->spendSoFar) / daysRemaining;
    }
    else
    {
        c->recDailyBudget = 0.0;
    }
    c->projectedSpend = c->spendSoFar + (c->yesterdaySpend * daysRemaining);
    c->totalOverUnder = c->projectedSpend - c->budget;
    c->dailyOverUnder = c->yesterdaySpend - c->recDailyBudget;

    if (c->pacePct > 110.0)
    {
        c->status = OVER;
    }
    else if (c->pacePct < 90.0)
    {
        c->status = UNDER;
    }
    else
        c->status = ON_PACE;
}

/*
Purpose: Free the memory allocated for a CampaignList.

Arguments:
    -list: pointer to the CampaignList to free/release allocated memory.

Returns: void/nothing.
*/
void freeCampaignList(CampaignList *list)
{
    if (list == NULL)
    {
        return;
    }
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}
