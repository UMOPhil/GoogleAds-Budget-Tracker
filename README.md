# Google Ads Budget Pacer (Final COS 135 Project)

## Description:

For my final project this program takes the data provided in the repo (campaign.csv) tracks your monthly advertising spend, outputs the numbers after crunching them, and gives you recommendations based on your campaign numbers. The colorizing of the report in terminal is what I've chosen to implement for this project as something that was not taught explicitly in class.

The inspiration to build this came from akvertise.com. The reverse pacing method is an advanced spending tactic that
is used to get a more consistent flow of clicks & leads for your Google Ads campaigns. 
You can also check it out here: https://youtu.be/PSlS3ovDxgM?si=Jt8AHqBXA1qYIyvl

Tools like this can cost anywhere from $149/month to $3000 a month at the enterprise level. This is built for the small business owner that is running Google Ads campaigns and wants to get more consistent lead flow without paying for a recurring monthly software subscription. To get the most out of this tool you will want to pace your campaigns 2x/week.

I'd advise doing it on a Monday so you can efficiently spend over the week and one more time on Friday to get the campaign spend ready for the weekend plus to check if any spikes in spend happened during the week. So throughout the month every monday and friday you can run the program in the terminal and this cadence will give you the most bang for your buck with the allocated monthly budgets you have set for the month on each of the campaigns.

## Instructions on how to use it (2 ways):

-This can be run from the terminal after executing make. 
-Or you can call the non-interactive version and just run pacer with the arguments 
and it will do everything one time. Interactive executes pacing on its own with no arguments.
./pacer campaign.csv 16 30 report.csv (16 represents day, 30 represents day in month. i.e. can change if you want)

-Fire up the terminal and type in the command make.

-then execute ./pacer itself with no arguments.
(if ./pacer is ran the executable goes into interactive mode)

-The program will immediately ask you for the name of the csv file in this repo (dummy data for this project).

-It will ask you what day it is in the month.

-It will ask you how many days in the month.

-A menu will appear with 4 options:

1. View budget pacing report.
-This will output your budget pacing report as a table in the terminal by reading the default data from the csv file.

3. View campaign recommendations.
-This will output the same recommendations in the report but, in actual sentence recommendations.
Looking at the recommendations like this will also advise you on daily budget changes in your ad account. 

5. Add a new campaign.
-This will add a new campaign to your report.
-It does so by asking you on the spot the following: Name of the campaign, Monthly budget for the campaign, spend so far aka how much did the campaign spend already in this month, and yesterdays spend for the campaign. The program will then crunch the numbers once more and tell you if its over or under pacing and by how much.

7. Export report to csv.
-This works with add new campaign or if you want to generate a report based on the input that was used in the beginning.
Once you are done adding your campaigns if you choose this option then a new report.csv will get generated.
The data from your newly added campaign will populate as a new line in your new report.csv. 

9. Exit
-If you want to end the program choose this option.

Heres the video link of how it works: 
https://www.loom.com/share/d1630b3799fd43c194601038682c890a

Thank you,
Phil Ramos.
