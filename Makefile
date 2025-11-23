SYSTEMC ?= /usr/local/systemc-2.3.4
INCDIR  = -I. -I$(SYSTEMC)/include
LIBDIR  = -L$(SYSTEMC)/lib-cygwin64
LIBS    = -lsystemc -lm

CXX      = g++
CXXFLAGS = -Wall -O2 -std=c++11 $(INCDIR)
LDFLAGS  = $(LIBDIR) $(LIBS)

SRCS = runAdaptiveEQ.cpp \
       adaptive_eq_top.cpp \
       ae_fir.cpp \
       mult.cpp \
       add.cpp \
       dff.cpp \
       sub.cpp \
       CoeffUpdateCell.cpp

OBJS   = $(SRCS:.cpp=.o)
TARGET = runAdaptiveEQ

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(OBJS) $(TARGET)
