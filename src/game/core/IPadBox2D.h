/*
 * Box2D's class names, which the iPad's units see before their own headers.
 *
 * The declarations emit nothing. GCC 4.2.1 orders some operands by the
 * numbers it gives declarations, so a unit that saw fewer headers than
 * retail's can differ by an operand order. A unit that needs them includes
 * this file first (docs/IPAD.md, "Earlier declarations").
 */
#ifndef WCH_IPAD_BOX2D_H
#define WCH_IPAD_BOX2D_H

class b2World; class b2Body; class b2Shape; class b2CircleShape; class b2PolygonShape; class b2Joint;
class b2DistanceJoint; class b2GearJoint; class b2MouseJoint; class b2PrismaticJoint; class b2PulleyJoint;
class b2RevoluteJoint; class b2Contact; class b2CircleContact; class b2PolygonContact;
class b2PolyAndCircleContact; class b2NullContact; class b2ContactSolver; class b2ContactManager;
class b2BroadPhase; class b2PairManager; class b2PairCallback; class b2Island; class b2BlockAllocator;
class b2StackAllocator; class b2DebugDraw;

#endif
