CC = gcc
CFLAGS = -Wall -Wextra -g 
LDFLAGS = -lm

OBJS = main.o campaign.o fileio.o report.o
TARGET = pacer

all: $(TARGET)

# if I want to change the numbers in the csv. I can do so here in the makefile where the arguments are
# & also in the csv file as long as the formatting is the same.

$(TARGET): $(OBJS) 
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(LDFLAGS)

main.o: main.c campaign.h fileio.h report.h
	$(CC) $(CFLAGS) -c main.c 

campaign.o: campaign.c campaign.h
	$(CC) $(CFLAGS) -c campaign.c

fileio.o: fileio.c fileio.h report.h campaign.h
	$(CC) $(CFLAGS) -c fileio.c

report.o: report.c report.h campaign.h
	$(CC) $(CFLAGS) -c report.c

run : $(TARGET) 
	./$(TARGET)

#run : $(TARGET) 
#	./$(TARGET) campaign.csv 16 30 report.csv 

clean: 
	rm -f $(OBJS) $(TARGET) report.csv

.PHONY: all run clean 





