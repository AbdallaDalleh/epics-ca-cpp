
CPP      = g++
SRCS    += main.cpp
PROGRAM  = main

INCDIRS += $(EPICS_BASE)/include/compiler/gcc
INCDIRS += $(EPICS_BASE)/include
INCDIRS += $(EPICS_BASE)/include/os/Linux
LIBDIRS += $(EPICS_BASE)/lib/linux-x86_64
LIBS    += ca Com

CPPFLAGS += -c
CPPFLAGS += -Wall -Werror
CPPFLAGS += -std=c++2a
CPPFLAGS += $(addprefix -I, $(INCDIRS))
LDFLAGS  += $(addprefix -L, $(LIBDIRS))
LDFLAGS  += $(addprefix -l, $(LIBS))

OBJS = $(addsuffix .o, $(basename $(SRCS)))

all: $(PROGRAM)

$(PROGRAM): $(OBJS)
	$(CPP) $(LDFLAGS) $^ -o $@

%.o: %.cpp
	$(CPP) $(CPPFLAGS) $< -o $@

clean:
	rm -f main $(OBJS)

