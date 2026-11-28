#include "logger.h"
#include "util.h"
#include<fstream>
using namespace std;

// File persistence for savegame.txt and game_summary.txt using primitive variables
bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
                         {
                          ofstream file(filename);
                          if (!file)
                            return 0;
                          else
                           {
                            file<<playerFloor<<endl;
                            file<<playerRoom<<endl;
                            file<<energy<<endl;
                            file<<time<<endl;
                            file<<score<<endl;
                            file<<inventoryCount<<endl;
                            file<<emergencyTripsLeft<<endl;
                             for(int i=0 ; i<inventoryCount ; i++)
                             {
                              file<<inventory[i]<<endl;
                              }
                              for(int i=0 ; i<NUM_OBJECTIVES ; i++)
                               {
                               if(objectives[i]==1)
                                file<<1<<endl;
                               else
                                file<<0<<endl;
                                 }
                               for(int i=0 ; i<NUM_FLOORS ; i++ )
                              {
                              for(int j=0 ; j<ROOMS_PER_FLOOR ; j++)
                               { 
                             file<<entityCounts[i][j]<<endl;
                               }
                              } 
                              for(int i=0 ; i<NUM_FLOORS ; i++)
                              {
                             for(int j=0 ; j<ROOMS_PER_FLOOR ; j++)
                             {
                             for(int k=0 ; k<entityCounts[i][j] ; k++)
                             {
                             file<<roomEntities[i][j][k]<<endl;
                              }
                               }
                               }
                              }
                            file.close();
                            return 1;
                           }

bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
                           {
                             ifstream file(filename);
                             if (!file)
                              return 0;
                              int tempPlayerFloor , tempPlayerRoom , tempEnergy , tempTime , tempScore , tempInventoryCount , tempEmergencyTripsLeft;
                              char tempInventory[MAX_INVENTORY_CAPACITY];
                              bool tempObjectives[NUM_OBJECTIVES];
                             file>>tempPlayerFloor;
                             if(file.fail())
                              return 0;
                             if(tempPlayerFloor<1 || tempPlayerFloor>NUM_FLOORS)
                              return 0;
                             file>>tempPlayerRoom;
                             if(file.fail())
                              return 0;
                             if(tempPlayerRoom<1 || tempPlayerRoom>ROOMS_PER_FLOOR)
                              return 0;
                             file>>tempEnergy;
                              if(file.fail())
                              return 0;
                              if(tempEnergy<0 || tempEnergy>MAX_ENERGY)
                               return 0;
                             file>>tempTime;
                              if(file.fail())
                              return 0;
                             if(tempTime<0 || tempTime>MAX_TIME)
                              return 0;
                             file>>tempScore;
                              if(file.fail())
                              return 0;
                             file>>tempInventoryCount;
                              if(file.fail())
                              return 0;
                             if(tempInventoryCount<0 || tempInventoryCount>MAX_INVENTORY_CAPACITY)
                              return 0;
                             file>>tempEmergencyTripsLeft;
                              if(file.fail())
                              return 0;
                             if(tempEmergencyTripsLeft<0 || tempEmergencyTripsLeft>3)
                              return 0;
                              for(int i=0 ; i<tempInventoryCount ; i++)
                             {
                              file>>tempInventory[i];
                              if(file.fail())
                               return 0;
                              }
                              int objective_value;
                               for(int i=0 ; i<NUM_OBJECTIVES ; i++)
                               {
                               file>>objective_value;
                               if(file.fail())
                               return 0;
                               if(objective_value!=0 && objective_value!=1)
                                return 0;
                               tempObjectives[i]=objective_value;
                                 }
                                  for(int i=0 ; i<NUM_FLOORS ; i++ )
                              {
                              for(int j=0 ; j<ROOMS_PER_FLOOR ; j++)
                               { 
                             file>>entityCounts[i][j];
                             if(file.fail())
                               return 0;
                             if(entityCounts[i][j]<0 || entityCounts[i][j]>MAX_ENTITIES_PER_ROOM)
                               return 0;
                               }
                              } 
                              for(int i=0 ; i<NUM_FLOORS ; i++)
                              {
                             for(int j=0 ; j<ROOMS_PER_FLOOR ; j++)
                             {
                             for(int k=0 ; k<entityCounts[i][j] ; k++)
                             {
                             file>>roomEntities[i][j][k];
                             if(file.fail())
                               return 0;
                              }
                               }
                               }
                             file.close();
                             return 1;
                           }

void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory)
                            {
                             ofstream file(filename);
                             if (!file)
                              return ;
                             file<<"Final score : "<<score<<endl;
                             file<<"Remaining Energy : "<<remainingEnergy<<endl;
                             file<<"Remaining Time : "<<remainingTime<<endl;
                             for(int i=0 ; i<NUM_OBJECTIVES ; i++)
                               {
                               if(objectives[i]==1)
                                file<<"Completed"<<endl;
                               else
                                file<<"Not Completed"<<endl;
                                 }
                              if(victory==0)
                              file<<"You Failed!!"<<endl;
                              else
                              file<<"VICTORYYYYY!!!!"<<endl;
                              file.close();
                            }