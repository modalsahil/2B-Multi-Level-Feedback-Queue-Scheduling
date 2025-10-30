#include <signal.h>   // kill
#include <unistd.h>   // usleep
#include <iostream>   // cout, cerr, endl
#include "scheduler.h"

Scheduler::Scheduler( int quantum ) {
    msec = ( quantum > 0 ) ? quantum : DEFAULT_QUANTUM;
}

bool Scheduler::addProcess( int pid ) {
    if ( kill( pid, SIGSTOP ) != 0 ) {
        cerr << "process[" << pid << "] can't be paused." << endl;
        return false;
    }
    queue[0].push( pid ); // enqueue this process
    return true;
}

void Scheduler::schedulerSleep( ) {
    usleep( msec );
    cerr << "scheduler: completed " << (++nQuantums) << " quantums" << endl;
}

void Scheduler::run_rr( ) {
    cerr << "scheduler (round robin): started" << endl;
    int current = 0;

    while ( true ) {
        if ( queue[0].size( ) == 0 )         // no more processes to terminate scheduler
            break;
        current = queue[0].front( );         // pick up the first process from the queue

        if ( kill( current, 0 ) == 0 ) {      // current process is alive
            cerr << "\nscheduler: resumed " << current << endl;
            kill( current, SIGCONT );           // run it for a next quantum
            schedulerSleep( );
            kill( current, SIGSTOP );
        }

        queue[0].pop( );
        if ( kill( current, 0 ) == 0 ) {     // current process is still alive
            queue[0].push( current );
        }
        else { // current process is dead
            cerr << "scheduler: confirmed " << current << "'s termination" << endl;
            current = 0;
        }
    }
    cerr << "scheduler: has no more process to run" << endl;
}

void Scheduler::run_mfq( ) {
    cerr << "scheduler (multilevel feedback queue): started" << endl;
    int current = 0;  // current pid
    int previous = 0; // previous pid

    int slices[3];                          // slice[i] means that level i's current time slice.
    for ( int i = 0; i < 3; i++ )
        slices[i] = 0;                        // all levels start slice 0.

    while ( true ) {
        int level = 0;
        for ( ; level < 3; level++ ) {
            // if the current level's slice is 0.
            // check the current level queue is empty.
            // if so, go to a next lower level queue.
            // otherwise, pick up a pid from this queue
            // if the current level's slide is 1, 2, or 3,
            // the previous process should run continuously.
            if ( slices[level] == 0 ) {
                if ( queue[level].empty() ) {
                    continue;
                } else {
                    current = queue[level].front();
                    queue[level].pop();
                    slices[level] = 1 << level;
                    for ( int k = 0; k < 3; k++ )
                        if ( k != level ) slices[k] = 0;
                    previous = current;
                    break;
                }
            } else {
                current = previous;
                break;
            }
        }
        // if we reached level 3, (i.e., the lowest level) and found no processes to schedule
        // finish scheduler.cpp
        if (level == 3) {
            break;
        }

        // check if a process to run is still active.
        // if so, resumt it, calls schedulerSleep( ) to give a time quantum.
        // then, suspends it.
        if (kill(current, 0) == 0) {
            cerr <<"\nscheduler: resumed " << current << endl;
            kill(current, SIGCONT);
            schedulerSleep();
            kill(current, SIGSTOP);
        } else {
            cerr << "scheduler: confirmed " << current << "'s termination" << endl;
            slices[level] = 0;
            previous = 0;
            current = 0;
            continue;
        }

        // check if this process is still active.
        // if so and if the current level is 1 or 2, shift to a next slice
        // if the next slice was wrapped back to 0. this pid should
        // go to the next level queue or
        // go back to the lowest level queue
        if (kill(current, 0) == 0) { //if still active
            slices[level]--; //decremement slices. why??
            if (slices[level] > 0) { 
                previous = current; //why make previous = curent?
                continue;
            }
            if (level < 2) {
                queue[level + 1].push(current);
            } else {
                queue[2].push(current);
            }
            slices[level] = 0;
            previous = 0;
            current = 0;
        } else {
            // current process is dead, print out:
            cerr << "scheduler: confirmed " << current << "'s termination" << endl;
            slices[level] = 0;
            previous = 0;
            current = 0;
        }
    }
    cerr << "scheduler: has no more process to run" << endl;
}