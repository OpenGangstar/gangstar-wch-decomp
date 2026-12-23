#ifndef WCH_MISSIONS_SIDE_MISSION_ENABLE_CHECKPOINTS_H
#define WCH_MISSIONS_SIDE_MISSION_ENABLE_CHECKPOINTS_H

// SideMission::enableCheckpoints. SideMission.cpp includes this once, where each
// version needs it: the Android bytes need it last, the iPad's guard slots early.
Checkpoint* SideMission::enableCheckpoints(irr::core::array<Checkpoint*>& checkpoints,
    irr::core::vector3d<float> position)
{
#if defined(__APPLE__)
    int nearest = 0;
    float best = position.getDistanceFromSQ(checkpoints.data[0]->GetPosition()); // iPad: weak helper
#else
    int nearest = 0;
    float best = (position - checkpoints.data[0]->GetPosition()).getLengthSQ();
#endif
    checkpoints[0]->enable();
    ScriptManager::displayOnMinimap(checkpoints[0], true, true);
#if defined(__APPLE__)
    for (int i = 0; i < checkpoints.size(); ++i) { // iPad: implicit unsigned compare, operator[]
        checkpoints[i]->enable();
        ScriptManager::displayOnMinimap(checkpoints[i], true, true);
        float distance = position.getDistanceFromSQ(checkpoints[i]->GetPosition());
#else
    for (int i = 0; static_cast<unsigned int>(i) < checkpoints.size(); ++i) {
        checkpoints.data[i]->enable();
        ScriptManager::displayOnMinimap(checkpoints.data[i], true, true);
        float distance = position.getDistanceFromSQ(checkpoints.data[i]->GetPosition());
#endif
        if (distance < best) {
            best = distance;
            nearest = i;
        }
    }
    return checkpoints.data[nearest];
}

#endif
