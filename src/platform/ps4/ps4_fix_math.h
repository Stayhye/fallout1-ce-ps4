#pragma once

#ifdef __cplusplus
extern "C" {
int abs(int);
long labs(long);
long long llabs(long long);

// libc++'s __threading_support calls nanosleep(), but the OpenOrbis libc
// headers don't declare it. Defined (weak) in src/platform/ps4/ps4.cc.
struct timespec;
int nanosleep(const struct timespec*, struct timespec*);
}
#endif
