CC = gcc
CLFAGS = -Wall -Wextra -g 
LDFLAGS = -lm

OBJS = main.o campaign.o fileio.o report.o
TARGET = pacer

all: $(TARGET)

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
	./$(TARGET) campaigns.csv 16 30 report.csv

clean: 
	rm -f $(OBJS) $(TARGET) report.csv

.PHONY: all run clean 





