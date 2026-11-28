#include "physics.h"
#include "util.h"
#include "config.h"
const char CONN_LIFT1='A';
const char CONN_LIFT2 = 'B';
const char CONN_STAIRS = 'S';
// Movement validation and resource adjustments without structures
bool isDirectlyConnected(int fromF, int fromR, int toF, int toR,
                         const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                         char& outConnType)
{
outConnType=CONN_NONE;
if(fromF<1 || fromF>5)
 {
  return 0;
 }
 if(fromR<1 || fromR>4)
 {
  return 0;
 }
 if(toF<1 || toF>5)
 {
  return 0;
 }
 if(toR<1 || toR>4)
 {
  return 0;
 }
 if(fromF==toF) //horizontal connection
 {

if(toR!=(fromR+1) && toR!=(fromR-1))
 return 0;
int floor_index=fromF-1;
int smaller_room;
if(fromR<toR)
{
   smaller_room=fromR;
}
else
smaller_room=toR;
int connection_index=smaller_room-1;
outConnType=horizontalConn[floor_index][connection_index];
if(outConnType==CONN_NONE)
return 0;
else
return 1;
}
else //vertical connection
{
 int lower_floor, higher_floor;
 if(fromF<toF)
 {
  lower_floor=fromF;
  higher_floor=toF;
 }
 else
 {
  lower_floor=toF;
  higher_floor=fromF;
 }
  if(fromR==1 && toR==1)  //because stairs are only avaialable in the room 1 of the floors.....
  {
    if(lower_floor==1 && higher_floor==2)
    {
      outConnType=CONN_STAIRS;
      return 1;
    }
    else if(lower_floor==2 && higher_floor==3)
    {
      outConnType=CONN_STAIRS;
      return 1;
    }
    else if(lower_floor==4 && higher_floor==5)
    {
      outConnType=CONN_STAIRS;
      return 1;
    }
  }
  if(lower_floor==1 && higher_floor==2) //lift 1
  {
    if((fromR==2 || fromR==3) && (toR==2 || toR==3))
    {
    outConnType = CONN_LIFT1;
    return 1;
    }
  } 
  if(fromR==4 && toR==4) //lift2
  {
    if(lower_floor==2 && higher_floor==4)
    {
    outConnType = CONN_LIFT2;
    return 1;
    }
    else if (lower_floor==2 && higher_floor==5)
    {
    outConnType = CONN_LIFT2;
    return 1;
    }
    else if (lower_floor==4 && higher_floor==5)
    {
    outConnType = CONN_LIFT2;
    return 1;
    }
  }
}
return 0;
}

bool canTraverse(int targetFloor, int targetRoom, char connType,
                 const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                 int emergencyTripsLeft, bool lift2Operational)
                 {
    if(connType==CONN_DOOR)
    return 1;
    else if(connType==CONN_WINDOW)
    return 1;
    else if(connType==CONN_LOCKED_DOOR)
    {
    if(hasItem(inventory,inventoryCount, ENT_MASTER_KEY)==1)
    return 1;
    else
    return 0;
    }
    else if(connType==CONN_SOLID_WALL)
    return 0;
    else if(connType==CONN_STAIRS)
    return 1;
    else if (connType==CONN_LIFT1)
    return 1;
    else if(connType==CONN_LIFT2)
    {
      if(lift2Operational==1 || emergencyTripsLeft>0)
      return 1;
      else
      return 0;
    }
    else 
    return 0;
                 }

void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime)
{
  energy = clampInt(energy + deltaEnergy , 0 , MAX_ENERGY);
  time = clampInt (time + deltaTime , 0 , MAX_TIME);
}
void applyScoreDelta(int& score, int deltaScore)
{
  score+=deltaScore;
}
 bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol)
{
 for(int i=0 ; i<inventoryCount ; i++)
  {
    if(inventory[i]==itemSymbol)
    return 1;
  }
return 0;
}
bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol)
{
    if(inventoryCount==MAX_INVENTORY_CAPACITY)
    return 0;
    else
    {
    inventory[inventoryCount]=itemSymbol;
    inventoryCount+=1;
    return 1;
    }
}
bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol)
{
    for(int i=0 ; i<inventoryCount ; i++)
    {
        if(inventory[i]==itemSymbol)
        {
            for(int j=i ; j<(inventoryCount-1) ; j++)
            {
                inventory[j]=inventory[j+1];
            }
            inventoryCount-=1;
            return 1;
        }
    }
    return 0;
}