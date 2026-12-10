#include "acequia_manager.h"
#include "gate_controller.h"
#include <iostream>



void solveProblems(WaterManager& manager)
{
	GateController* ctrl = manager.getController();
    if (!ctrl) return;

    while (!manager.allResidentsSatisfied() && manager.hasStepsRemaining()) 
    {
        int step = manager.getStepCount();

        if (step >= 15 && step <= 40) 
        {
            // close check gate 1 to allow pressure
            ctrl->setOpening("CHK-1", 0.75);

            // Open the resident turnouts 
            ctrl->setOpening("TO-1A", 0.45);
            ctrl->setOpening("TO-1B", 0.50);
            ctrl->setOpening("TO-1C", 0.55);

            // Keep downstream turnouts closed while pressure builds 
            ctrl->closeGate("TO-2A");
            ctrl->closeGate("TO-2B");
            ctrl->closeGate("TO-3A");
            ctrl->setOpening("CHK-2", 0.75);
        }
        else if (step >= 35 && step <= 60)
        {
            //opening check gate 2 more to flow into check gate 3
            ctrl->setOpening("CHK-2", 0.85);
            ctrl->setOpening("CHK-3", 0.55);

            //closing resident turnouts 1-A, 1-B, 1-C
            ctrl->closeGate("TO-1A");
            ctrl->closeGate("TO-1B");
            ctrl->closeGate("TO-1C");

            //opening lower gates
            ctrl->setOpening("TO-2A", 0.55);
            ctrl->setOpening("TO-2B", 0.55);

        }
        else
        {
            //opening check gate 2 more to flow into check gate 3
            ctrl->setOpening("CHK-2", 0.65);
            ctrl->setOpening("CHK-3", 0.70);

            //closing resident turnouts 1-A, 1-B, 1-C
            ctrl->closeGate("TO-2A");
            ctrl->closeGate("TO-2B");

            //opening gate 3
            ctrl->setOpening("TO-3A", 0.55);
        }
        //this moves the step forward
        manager.step();

        // if (step % 10){
        //     ctrl->printGateStates();
        // }
    }
}

