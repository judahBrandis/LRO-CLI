CC = gcc
CFLAGS = -Wall -Wextra -g \
	-IjudahLibraries/buildingTargets \
	-IjudahLibraries/judahAlloy \
	-IjudahLibraries/judahBuilding \
	-IjudahLibraries/judahFacility \
	-IjudahLibraries/judahFile \
	-IjudahLibraries/judahMisc

SRCS = spaceGame.c \
	judahLibraries/buildingTargets/buildingTargets.c \
	judahLibraries/judahAlloy/judahAlloy.c \
	judahLibraries/judahBuilding/judahBuilding.c \
	judahLibraries/judahFacility/judahFacility.c \
	judahLibraries/judahFile/judahFile.c \
	judahLibraries/judahMisc/judahMisc.c

TARGET = spaceGame

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) -lm

clean:
	rm -f $(TARGET) $(TARGET).exe