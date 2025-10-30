#include "scheduler.h"
#include <iostream> // cout, cerr, endl
#include <signal.h> // kill
#include <unistd.h> // usleep

Scheduler::Scheduler(int quantum) {
    msec = (quantum > 0) ? quantum : DEFAULT_QUANTUM;
}

bool Scheduler::addProcess(int pid) {
    if (kill(pid, SIGSTOP) != 0) {
        cerr << "process[" << pid << "] can't be paused." << endl;
        return false;
    }
    queue[0].push(pid); // enqueue this process
    return true;
}

void Scheduler::schedulerSleep() {
    usleep(msec);
    cerr << "scheduler: completed " << (++nQuantums) << " quantums" << endl;
}

void Scheduler::run_rr() {
    cerr << "scheduler (round robin): started" << endl;
    int current = 0;

    while (true) {
        if (queue[0].size() == 0) // no more processes to terminate scheduler
            break;
        current = queue[0].front(); // pick up the first process from the queue

        if (kill(current, 0) == 0) { // current process is alive
            cerr << "\nscheduler: resumed " << current << endl;
            kill(current, SIGCONT); // run it for a next quantum
            schedulerSleep();
            kill(current, SIGSTOP);
        }

        queue[0].pop();
        if (kill(current, 0) == 0) { // current process is still alive
            queue[0].push(current);
        } else { // current process is dead
            cerr << "scheduler: confirmed " << current << "'s termination" << endl;
            current = 0;
        }
    }
    cerr << "scheduler: has no more process to run" << endl;
}

void Scheduler::run_mfq() {
    cerr << "scheduler (multilevel feedback queue): started" << endl;
    int current = 0;  // current pid
    int previous = 0; // previous pid

    int slices[3]; // slice[i] means that level i's current time slice.
    for (int i = 0; i < 3; i++)
        slices[i] = 0; // all levels start slice 0.

      int max_slices[] = {1,2,4};

    while (true) {
        int level = 0;
        for (; level < 3; level++) {
            if (slices[level] == 0) {
                if (queue[level].empty()) {
                    // i think we do nothing and go to the next level,
                    continue;
                } else {
                    // queue not empty
                    current = queue[level].front();

                    // if process is not done, add it the nextqueue
                }
            }

            if (kill(current, 0) == 0) { // current process is alive
                cerr << "\nscheduler: resumed " << current << endl;
                kill(current, SIGCONT); // run it for a next quantum
                schedulerSleep();       // waits for quantum to finish
                kill(current, SIGSTOP); // suspends current pid

                // pop off top
                queue[level].pop();
            }

            // check if proces that was just run is done or still needs processing
            if (kill(current, 0) == 0) {
                // put it in the right queue

                //check if process is in queue 1 and incremement quantum time
                if(level == 0 && slices[level] < 1){
                    slices[level]++;
                } else { //when quantum time is maxed out, add it to the next queue
                    slices[level] = 0;
                    queue[level+1].push(current);
                }

                //when to save current to previous

                //queue 2
                if (level == 1 && slices[level] < 2) {
                    slices[level]++;

                } else {
                    slices[level] = 0; 
                    queue[level+1].push(current);
                }

                if (level == 2 && slices[level] < 3) {
                    slices[level]++;
                } else {
                    queue[level].push(current);
                }


            } else {             // not active
                slices[level]--; //???
            }

            // check if this process is still active. <-
            // if so and if the current level is 1 or 2, shift to a next slice <-
            // if the next slice was wrapped back to 0. this pid should <-
            // go to the next level queue or
            // go back to the lowest level queue
            // current process is dead, print out:

            // if the current level's slice is 0.
            // check the current level queue is empty.
            // if so, go to a next lower level queue by iterating the loop
            // otherwise, pick up a pid from this queue
            // if the current level's slice is 1, 2, or 3, the previous process should run continuously.
        }
        // if we reached level 3, (i.e., the lowest level) and found no processes to schedule
        // finish scheduler.cpp

        // check if a process to run is still active.
        // if so, resumt it, calls schedulerSleep( ) to give a time quantum.
        // then, suspends it.

        // check if this process is still active. <-
        // if so and if the current level is 1 or 2, shift to a next slice <-
        // if the next slice was wrapped back to 0. this pid should <-
        // go to the next level queue or
        // go back to the lowest level queue
        // current process is dead, print out:
        cerr << "scheduler: confirmed " << current << "'s termination" << endl;
    }
    cerr << "scheduler: has no more process to run" << endl;
}



//when you grab a process, incremmenet the slice, 1 slice unit = 1 second
//when it maxes out, thats when you move the process to the next queue.

//i think when you check if the process is done, and it is, decremenent it,
//when it hits back to 0, that means we are done with that queue i think most likely







/*

q1

ssh uw1-320-30
cd ~/src




*/