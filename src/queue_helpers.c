#include "q_incs.h"
#include <stdatomic.h>
#include <threads.h> // Requires C11 support 
#include "get_time_usec.h"
#include "queue_helpers.h"
int
mark_write_done(
    int *ptr_q_loc
    )
{
  int status = 0;
  int l_expected = 1, l_desired = 2;
  bool rslt = __atomic_compare_exchange(ptr_q_loc,
      &l_expected, &l_desired, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
  if ( !rslt ) { go_BYE(-1); }
BYE:
  return status;
}

int
release_read(
    int *ptr_q_loc
    )
{
  int status = 0;
  int l_expected = 3, l_desired = 2;
  bool rslt = __atomic_compare_exchange(ptr_q_loc,
      &l_expected, &l_desired, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
  if ( !rslt ) { go_BYE(-1); }
BYE:
  return status;
}

int
mark_read_done(
    int *ptr_q_loc
    )
{
  int status = 0;
  int l_expected = 3, l_desired = 0;
  bool rslt = __atomic_compare_exchange(ptr_q_loc,
      &l_expected, &l_desired, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
  if ( !rslt ) { go_BYE(-1); }
BYE:
  return status;
}

void
wait_for_spot(
    int *q_loc, 
    int qidx, 
    int expected,
    int desired,
    uint64_t max_t_sleep,
    uint64_t *ptr_t_sleep
    )
{
  uint64_t l_t_sleep = 0;
  for ( ; ; ) {
    int l_expected = expected;
    int l_desired  = desired;
    bool rslt = __atomic_compare_exchange(
        &(q_loc[qidx]), &l_expected, &l_desired, false, 
        __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    // if spot is busy, then skip to next spot
    if ( rslt ) { 
      // printf("Placed data in position %u\n", qidx);
      break; 
    }
    // wait a bit for an empty spot 
    uint64_t t1 = get_time_usec();
    struct timespec  tmspec = { .tv_sec = 0, .tv_nsec = 10 * 1000000 };
    nanosleep(&tmspec, NULL);
    // ALSO WORKS thrd_sleep(&(struct timespec){.tv_nsec = 10000000}, NULL);
    uint64_t t2 = get_time_usec();
    *ptr_t_sleep += (t2-t1);
    l_t_sleep += (t2-t1);
    if ( ( max_t_sleep > 0U ) && ( l_t_sleep > max_t_sleep ) ) { break; }
  }
}

bool
is_all_done(
    _Atomic int *ptr_prod_done, // 1 if producer is done, 0 otherwise
    uint64_t *ptr_num_produced,
    uint64_t *ptr_num_consumed
    )
{

  // find out if surveyor is done 
  int prod_done;
  __atomic_load(ptr_prod_done, &prod_done, 0);
  // find out if you have read everything surveyor has written
  uint64_t num_produced;
  uint64_t num_consumed;
  __atomic_load(ptr_num_produced, &num_produced, 0);
  __atomic_load(ptr_num_consumed, &num_consumed, 0);
  if ( ( prod_done == 1 ) && 
      ( num_produced == num_consumed ) ) { 
    return true;
  }
  else {
    return false;
  }
}
int
get_free_spot(
    int *q_loc,  // [nQ]
    uint32_t nQ,
    int expected,
    int desired,
    uint64_t max_t_sleep,
    uint64_t *ptr_t_sleep
    )
{
  uint64_t l_t_sleep = 0;
  if ( q_loc == NULL ) { return -1; }
  if ( nQ == 0U ) { return -1; }
  if ( expected == desired ) { return -1; }
  bool found = false;
  int qidx = -1;
  for ( ; ; ) {
    for ( uint32_t i = 0; i < nQ; i++ ) { 
      int l_expected = expected;
      int l_desired  = desired;
      bool rslt = __atomic_compare_exchange(
          &(q_loc[i]), &l_expected, &l_desired, false, 
          __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
      // if spot is busy, then skip to next spot
      if ( rslt ) { 
        found = true; qidx = (int)i; break;
      }
    }
    if ( found ) { break; }
    // wait a bit for an empty spot 
    uint64_t t1 = get_time_usec();
    struct timespec  tmspec = { .tv_sec = 0, .tv_nsec = 10 * 1000000 };
    nanosleep(&tmspec, NULL);
    uint64_t t2 = get_time_usec();
    *ptr_t_sleep += (t2-t1);
    l_t_sleep += (t2-t1);
    if ( ( max_t_sleep > 0U ) && ( l_t_sleep > max_t_sleep ) ) { break; }
  }
  return qidx;
}

int
acquire_lock(
    _Atomic int *ptr_lock,
    int expected,
    int desired,
    int max_wait_msec,
    bool *ptr_lock_got
    )
{
  int status = 0;
  uint64_t t_sleep = 0;

  *ptr_lock_got = false;
  for ( ; ; ) { 
    bool rslt = __atomic_compare_exchange(
        ptr_lock, &expected, &desired, false, 
        __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    if ( rslt ) { 
      *ptr_lock_got = true;
      break;
    }
    else { // wait a bit and try again
      uint64_t t1 = get_time_usec();
      struct timespec  tmspec = { .tv_sec = 0, .tv_nsec = 1000000 };
      nanosleep(&tmspec, NULL);
      uint64_t t2 = get_time_usec();
      t_sleep += (t2-t1) / 1000U; 
      if ( ( max_wait_msec > 0 ) && ( t_sleep > (uint64_t)max_wait_msec ) ) {
        *ptr_lock_got = false;
        break;
      }
    }
  }
  return status;
}
int
release_lock(
    _Atomic int *ptr_lock,
    int expected,
    int desired
    )
{
  int status = 0;
  int l_expected = expected; // experimental
  int l_desired  = desired; // experimental
  bool rslt = __atomic_compare_exchange(
        ptr_lock, &l_expected, &l_desired, false, 
        __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
  if ( !rslt ) { go_BYE(-1); }
BYE:
  return status;
}
int
acquire_lock64(
    _Atomic uint64_t *ptr_lock,
    uint64_t expected,
    uint64_t desired,
    int max_wait_msec,
    bool *ptr_lock_got
    )
{
  int status = 0;
  uint64_t t_sleep = 0;
  uint64_t l_expected = expected; // experimental
  uint64_t l_desired  = desired; // experimental

  *ptr_lock_got = false;
  for ( ; ; ) { 
    bool rslt = __atomic_compare_exchange(
        ptr_lock, &l_expected, &l_desired, false, 
        __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    if ( rslt ) { 
      *ptr_lock_got = true;
      break;
    }
    else { // wait a bit and try again
      uint64_t t1 = get_time_usec();
      struct timespec  tmspec = { .tv_sec = 0, .tv_nsec = 1000000 };
      nanosleep(&tmspec, NULL);
      uint64_t t2 = get_time_usec();
      t_sleep += (t2-t1) / 1000U; 
      if ( ( max_wait_msec > 0 ) && ( t_sleep > (uint64_t)max_wait_msec ) ) {
        *ptr_lock_got = false;
        break;
      }
    }
  }
  return status;
}
int
release_lock64(
    _Atomic uint64_t *ptr_lock,
    uint64_t expected,
    uint64_t desired
    )
{
  int status = 0;
  uint64_t l_expected = expected; // experimental
  uint64_t l_desired  = desired; // experimental
  uint64_t l_lock;
  __atomic_load(ptr_lock, &l_lock, 0);
  bool rslt = __atomic_compare_exchange(
        ptr_lock, &l_expected, &l_desired, false, 
        __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
  if ( !rslt ) { 
    (void)printf("l_lock = %" PRIu64 "\n", l_lock);
    (void)printf("desired = %" PRIu64 "\n", desired);
    (void)printf("expected = %" PRIu64 "\n", expected);
    (void)printf("l_desired = %" PRIu64 "\n", l_desired);
    (void)printf("l_expected = %" PRIu64 "\n", l_expected);
    go_BYE(-1); 
  }
BYE:
  return status;
}
int
lock64(
    _Atomic uint64_t *ptr_lock
    )
{
  int status = 0;
  uint64_t l_lock, desired, expected;
  for ( ; ; ) { 
    __atomic_load(ptr_lock, &l_lock, 0);
    expected = l_lock;
    if ( (l_lock & 0x1U) == 1 ) { // odd number => locked
      struct timespec  tmspec = { .tv_sec = 0, .tv_nsec = 1000000 };
      nanosleep(&tmspec, NULL);
      continue;
    }
    // even number => free
    desired = expected + 1U;
    bool rslt = __atomic_compare_exchange(
        ptr_lock, &expected, &desired, false, 
        __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    if ( rslt ) { break; }
    struct timespec  tmspec = { .tv_sec = 0, .tv_nsec = 1000000 };
    nanosleep(&tmspec, NULL);
  }
  return status;
}

int
unlock64(
    _Atomic uint64_t *ptr_lock
    )
{
  int status = 0;
  uint64_t l_lock, desired, expected;

  __atomic_load(ptr_lock, &l_lock, 0);
  if ( (l_lock & 0x1U) != 1 ) { go_BYE(-1); }
  expected = l_lock;
  desired = expected + 1U; 
  bool rslt = __atomic_compare_exchange(
        ptr_lock, &expected, &desired, false, 
        __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
  if ( !rslt ) { go_BYE(-1); }
BYE:
  return status;
}
