CXX = g++
CXXFLAGS = -std=c++14 -Wall -O2
TARGET = CabBookingApp.exe

SRCS = Person.cpp Customer.cpp Driver.cpp Cab.cpp MiniCab.cpp SedanCab.cpp SUVCab.cpp CabFactory.cpp Trip.cpp UIAnimations.cpp BookingManager.cpp main.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) *.csv
