#include "viewer_iface.h"
#include "util.h"
#include<iostream>
#include "level.h"
using namespace std;

// Terminal UI and dashboard rendering using primitive parameters
void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score,
                     const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                     int emergencyTripsLeft)
                     {
                      printHeader("***PLAYER DASHBOARD***");
                      if(playerFloor<1 || playerFloor>5)
                      {
                        cout<<"Invalid floor Number"<<endl;
                        return;
                      }
                      cout<<"Player's Floor Number : "<<playerFloor<<endl;
                       if(playerRoom<1 || playerRoom>4)
                      {
                        cout<<"Invalid room Number"<<endl;
                        return;
                      }
                      cout<<"Player's Room Number : "<<playerRoom<<endl;
                       if(energy<0 || energy>MAX_ENERGY)
                      {
                        cout<<"Invalid energy"<<endl;
                        return;
                      }
                      cout<<"Energy : "<< energy<<endl;
                       if(time<0 || time>MAX_TIME)
                      {
                        cout<<"Invalid time"<<endl;
                        return;
                      }
                      cout<<"Time : "<< time<<endl;
                      cout<<"Score : "<< score<<endl;
                       if(inventoryCount>MAX_INVENTORY_CAPACITY || inventoryCount<0)
                      {
                        cout<<"Invalid Inventory Count!!!"<<endl;
                        return ;
                      }
                      cout<<"Inventory Count : "<< inventoryCount<<endl;
                      if(emergencyTripsLeft<0 || emergencyTripsLeft>3)
                      {
                        cout<<"Invalid emergency trips"<<endl;
                        return;
                      }
                      cout<<"Emergency Trips Left : "<< emergencyTripsLeft<<endl;
                      printHeader("~~INVENTORY~~");
                      cout<<"Inventory : ";
                      for(int i=0 ; i<inventoryCount ; i++)
                      {
                       cout<<getEntityName(inventory[i])<<" ";
                      }
                      cout<<endl;
                     }

void renderRoomDetails(int floor, int room,
                       const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                       int entityCount)
                       {
                        if(floor<1 || floor>5)
                      {
                        cout<<"Invalid floor Number"<<endl;
                        return;
                      }
                       if(room<1 || room>4)
                      {
                        cout<<"Invalid room Number"<<endl;
                        return;
                      }
                      if(entityCount<0 || entityCount>MAX_ENTITIES_PER_ROOM)
                      {
                        cout<<"invalid entity count"<<endl;
                        return;
                      }
                        cout<<"Entity Count : "<<entityCount<<endl;
                        if(entityCount==0)
                        {
                          cout<<"No entities in this room";
                        }
                        else 
                        {
                        cout<<"Room Entities : ";
                        for(int i=0 ; i<entityCount ; i++)
                        {
                            cout<<getEntityName(roomEntities[floor-1][room-1][i])<<" ";
                        }
                      }
                       cout<<endl;
                    }

void renderAsciiBuilding(int playerFloor, int playerRoom)
{
   if(playerFloor<1 || playerFloor>5)
                      {
                        cout<<"Invalid floor Number"<<endl;
                        return;
                      }
  if(playerRoom<1 || playerRoom>4)
                      {
                        cout<<"Invalid room Number"<<endl;
                        return;
                      } 
   cout<<"         Rooms"<<endl;   
    const char connections[NUM_FLOORS][ROOMS_PER_FLOOR-1]={
      {'W' , ' ' , 'D'} , {'D' , ' ' , 'D'} , {'L' , 'W' , 'D'} , {'W' , '#' , 'D'} , {'D' , 'D' , 'W'}
    };                    
  for(int i=NUM_FLOORS ; i>=1 ; i--)
  {
    cout<<"Floor "<<i<<" : ";
    for(int j=1 ; j<=ROOMS_PER_FLOOR ; j++)
    {
     if(i==playerFloor && j==playerRoom)
     {
      cout<<"P"<<" (F"<<i<<"-R"<<j<<") ";
     }
     else
     {
      cout<<"F"<<i<<"-R"<<j<<" ";
     }
      if(j<ROOMS_PER_FLOOR)
       cout<<" -"<<connections[i-1][j-1]<<"- ";
    }
    if(i==1)
    {
     cout<<" Stairs : S1 at R1 ";
     cout<<" Lift 1 at R2/R3 ";
    }
    else if (i==2)
    {
     cout<<" Stairs: S1,S2 at R1 ";
     cout<<" Lift 1 at R2/R3 ";
     cout<<" Lift 2 at R4 ";
    }
    else if (i==3)
    { 
     cout<<" Stairs: S2 at R1 ";
    }
    else 
    {
     cout<<" Stairs: S3 at R1 ";
     cout<<" Lift 2 at R4 ";
    }
    cout<<endl;
  }
  cout<<"P = Player's current position"<<endl;
  cout<<"D = Door , W = Window , L = Locked Door , # = Wall"<<endl;
  cout<<"Lift 1 = R2/R3 on Floors 1 and 2"<<endl;
  cout<<"Lift 2 = R4 on Floors 2, 4 and 5"<<endl;
}
void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES])
{
    const char *objectiveNames[ ] = { "Master Key", "Clue 4" , "Clue 2" , "Clue 7" , "Cabinet Unlocked" , "Train Key" , "Fuse Collected" , "Fuse Installed" , "Lift Pass" , "Lift 2 Active" , "Passenger Rescued" , "Cat Carrier" , "Cat Secured" , "Train Prepared" , "Mission Won" , "Mission Failed" };
    for(int i=0 ; i<NUM_OBJECTIVES ; i++)
    {
      if(objectives[i]==1)
      {
        cout<<"[done] "<<objectiveNames[i]<<endl;
      }
      else
      {
        cout<<"[    ] "<<objectiveNames[i]<<endl;
      }
    }
}