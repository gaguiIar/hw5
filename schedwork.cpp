#ifndef RECCHECK
#include <set>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
// add or remove necessary headers as you please

#endif

#include "schedwork.h"

using namespace std;

// a constant that can be used to indicate an INVALID 
// worker ID if that is useful to your implementation.
// Feel free to not use or delete.
static const Worker_T INVALID_ID = (unsigned int)-1;


// Add prototypes for any helper functions here
bool schedule_helper(const AvailabilityMatrix& avail,
                     const size_t dailyNeed,
                     const size_t maxShifts, 
                     DailySchedule& sched, 
                    vector<size_t>& shifts_assigned,
                    size_t day,
                    size_t worker_slot);
bool workerScheduled(const DailySchedule& sched,
                     size_t day, 
                     size_t slot,
                     Worker_T worker);

// Add your implementation of schedule() and other helper functions here

bool schedule(
    const AvailabilityMatrix& avail,
    const size_t dailyNeed,
    const size_t maxShifts,
    DailySchedule& sched
)
{
    if(avail.size() == 0U){
        return false;
    }
    sched.clear();
    // Add your code below
    size_t days = avail.size();
    size_t workers = avail[0].size();
    if(dailyNeed > workers) {
        return 0; //impossible to fufill schedule
    }
    sched.clear();
    sched.resize(days, vector<Worker_T>(dailyNeed));

    vector<size_t> worker_shift_count(workers, 0);
    return schedule_helper(avail,dailyNeed, maxShifts, sched, worker_shift_count, 0, 0);
}

bool workerScheduled(const DailySchedule &sched,
                     size_t day,
                     size_t slot,
                     Worker_T worker)
{
    return std::find(sched[day].begin(),
                     sched[day].begin() + slot,
                     worker) != sched[day].begin() + slot;
}

bool schedule_helper(const AvailabilityMatrix& avail,
                     size_t dailyNeed,
                     size_t maxShifts,
                     DailySchedule& sched,
                     vector<size_t>& shifts_assigned,
                     size_t day,
                     size_t slot)
{
    size_t numDays    = avail.size();
    size_t numWorkers = avail[0].size();

    if (day == numDays) {
        return true;
    }

    if (slot == dailyNeed) {
        return schedule_helper(avail, dailyNeed, maxShifts,
                               sched, shifts_assigned,
                               day + 1, 0);
    }

    for (size_t workerId = 0; workerId < numWorkers; ++workerId) {

        bool available  = avail[day][workerId];
        bool underLimit = shifts_assigned[workerId] < maxShifts;
        bool notAlready = !workerScheduled(sched, day, slot, workerId);

        if (available && underLimit && notAlready) {
            sched[day][slot] = workerId;
            shifts_assigned[workerId]++;
            if (schedule_helper(avail, dailyNeed, maxShifts,
                                sched, shifts_assigned,
                                day, slot + 1)) {
                return true;
            }
            shifts_assigned[workerId]--;
        }
    }
    return false;
}