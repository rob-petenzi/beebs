// Common main.c for the benchmarks
//
// Copyright (C) 2014 Embecosm Limited and University of Bristol
//
// This file is part of the Bristol/Embecosm Embedded Benchmark Suite.
//
// Contributor: James Pallister <james.pallister@bristol.ac.uk>
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.

#include "support.h"

#pragma weak main
#pragma weak initialise_benchmark
#pragma weak verify_benchmark
#pragma weak benchmark_iters
#pragma weak reset_heap
#pragma weak split_trigger

int initialise_benchmark()
{
    return 0;
}

void reset_heap(void)
{
}

void split_trigger(void)
{
}

// each benchmark will need to override this function
// otherwise this function returns -1 to indicate no verification done
int verify_benchmark(int unused)
{
    return -1;
}

/**
 * Default iteration count for benchmarks that do not override benchmark_iters.
 *
 * Returns REPEAT_FACTOR.
 */
int __attribute__ ((weak, noinline))
benchmark_iters (void)
{
    return REPEAT_FACTOR;
}

int
main (void)
{
  int i;
  const int iters = benchmark_iters ();
  volatile int result;
  int correct;

  initialise_board ();
  initialise_benchmark ();
  start_trigger ();

  if (iters > 0) {
    initialise_benchmark ();
    result = benchmark ();
  }

  split_trigger ();

  for (i = 1; i < iters; i++) {
    initialise_benchmark ();
    result = benchmark ();
  }

  stop_trigger ();

  // bmarks that use arrays will check a global array rather than int result
  correct = verify_benchmark(result);

  return (!correct);
}

