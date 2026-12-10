#include "acequia_manager.h"
#include "gate_controller.h"
#include <iostream>



void solveProblems(WaterManager& manager)
{
	GateController* ctrl = manager.getController();
    if (!ctrl) return;

    while (!manager.allResidentsSatisfied() && manager.hasStepsRemaining()) 
    {
        // list of all residents, in turnout order (1A, 1B, 1C, 2A, 2B, 3A)
        std::vector<Resident*> residents = manager.getResidents();

        // section 1 is done when all three residents before CHK-1 are satisfied
        bool section1_done = residents[0]->isSatisfied() &&
                             residents[1]->isSatisfied() &&
                             residents[2]->isSatisfied();

        // section 2 is done when both residents before CHK-2 are satisfied
        bool section2_done = residents[3]->isSatisfied() &&
                             residents[4]->isSatisfied();

        if (!section1_done) // section 1 still needs water
        {
            // keep check gate 1 low to build pressure for section 1
            ctrl->setOpening("CHK-1", 0.30);

            // open each section 1 turnout until its resident is satisfied
            if (residents[0]->isSatisfied())
                ctrl->closeGate("TO-1A");
            else
                ctrl->setOpening("TO-1A", 1.0);

            if (residents[1]->isSatisfied())
                ctrl->closeGate("TO-1B");
            else
                ctrl->setOpening("TO-1B", 1.0);

            if (residents[2]->isSatisfied())
                ctrl->closeGate("TO-1C");
            else
                ctrl->setOpening("TO-1C", 1.0);

            // keep downstream turnouts closed while pressure builds
            ctrl->closeGate("TO-2A");
            ctrl->closeGate("TO-2B");
            ctrl->closeGate("TO-3A");
            ctrl->setOpening("CHK-2", 0.30);
        }
        else if (!section2_done) // section 1 done, section 2 still needs water
        {
            // section 1 is done, so close its turnouts
            ctrl->closeGate("TO-1A");
            ctrl->closeGate("TO-1B");
            ctrl->closeGate("TO-1C");

            // open check gate 1 so water flows into section 2
            ctrl->setOpening("CHK-1", 1.0);

            // open each section 2 turnout until its resident is satisfied
            if (residents[3]->isSatisfied())
                ctrl->closeGate("TO-2A");
            else
                ctrl->setOpening("TO-2A", 1.0);

            if (residents[4]->isSatisfied())
                ctrl->closeGate("TO-2B");
            else
                ctrl->setOpening("TO-2B", 1.0);

            // keep check gate 2 low to build pressure for section 2
            ctrl->setOpening("CHK-2", 0.30);
            ctrl->closeGate("TO-3A");
        }
        else // sections 1 and 2 done, section 3 still needs water
        {
            // section 2 is done, so close its turnouts
            ctrl->closeGate("TO-2A");
            ctrl->closeGate("TO-2B");

            // open both check gates so water reaches section 3
            ctrl->setOpening("CHK-1", 1.0);
            ctrl->setOpening("CHK-2", 1.0);

            // open the last turnout
            ctrl->setOpening("TO-3A", 1.0);
        }

        //this moves the step forward
        manager.step();

        // print the gate states every 10 steps
        if (manager.getStepCount() % 10 == 0){
            ctrl->printGateStates();
        }
    }
}
