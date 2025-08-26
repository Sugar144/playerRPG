#include <stdio.h>
#include <math.h>
#include <string.h>
#include <api.h>
#include <time.h>
#include <assert.h>

#include "data.h"
#include "ship.h"
#include "starbase.h"
#include "mission.h"

void appDataInit(tAppData *object) 
{
    /* Set parent folder as the default path */
    strcpy(object->path, "../");
    
    /* Initialize the ship table */
    shipTableInit(&(object->ships));
    
    /* Initialize the starbases table */
    starbaseTableInit(&(object->starbases));
    
    /* Initialize the missions table */
    missionTableInit(&(object->missions));
}

void appDataLoad(tAppData *object, tError *retVal) {
    char path[MAX_LINE];
    *retVal = OK;
    
    /* Load the table of starbases */
    snprintf(path,MAX_PATHNAME+MAX_FILENAME,"%sstarbases.txt", object->path);
    starbaseTableLoad(&(object->starbases), path, retVal);
    if(*retVal!=OK) {
        printf("ERROR: Error reading the file of starbases\n");
    }

    /* Load the table of ships */
    snprintf(path,MAX_PATHNAME+MAX_FILENAME,"%sships.txt", object->path);
    shipTableLoad(&(object->ships), path, retVal);
    if(*retVal!=OK) {
        printf("ERROR: Error reading the file of ships\n");
    }
    
    /* Load the table of missions */
    snprintf(path,MAX_PATHNAME+MAX_FILENAME,"%smissions.txt", object->path);
    missionTableLoad(&(object->missions), path, retVal);
    if(*retVal!=OK) {
        printf("ERROR: Error reading the file of missions\n");
    }
}

void appDataSave(tAppData object, tError *retVal)  {
    char path[MAX_LINE];
    *retVal = OK;
    
    /* Save the table of starbases */
    snprintf(path,MAX_PATHNAME+MAX_FILENAME,"%sstarbases.txt", object.path);
    starbaseTableSave(object.starbases, path, retVal);
    if(*retVal!=OK) {
        printf("ERROR: Error saving the file of starbases\n");
    }
    
    /* Save the table of ships */
    snprintf(path,MAX_PATHNAME+MAX_FILENAME,"%sships.txt", object.path);
    shipTableSave(object.ships, path, retVal);
    if(*retVal!=OK) {
        printf("ERROR: Error saving the file of ships\n");
    }
    
    /* Save the table of missions */
    snprintf(path,MAX_PATHNAME+MAX_FILENAME,"%smissions.txt", object.path);
    missionTableSave(object.missions, path, retVal);
    if(*retVal!=OK) {
        printf("ERROR: Error saving the file of missions\n");
    }
}

void appDataSetPath(tAppData *object, const char *path)  {		
    strncpy(object->path, path, MAX_PATHNAME-1);	
}


/*********************** 
 *        API
 **********************/

void getMissions(tAppData object, tMissionTable *result) {
    *result = object.missions;	    
}

void getStarbases(tAppData object, tStarbaseTable *result) {
    *result = object.starbases;	
}

void getStarbase(tAppData *object, tStarbaseId starbaseId, tStarbase *starbase, tError *retVal) {
    
    int i;
    *retVal = OK;

    /* Check if there is a starbase with this id */
    i = starbaseTableFind(object->starbases, starbaseId);
    if (i!=NO_STARBASE) {
        starbaseCpy(starbase,object->starbases.table[i]);
    } else {
        *retVal = ERR_ENTRY_NOT_FOUND;
    }
}

void addStarbase(tAppData *object, tStarbase starbase, tError *retVal) 
{
    *retVal = OK;
    tStarbase tmp;

    /* Check if there is another starbase with the same id */
    getStarbase(object, starbase.id, &tmp, retVal);
    if(*retVal==OK) {
        *retVal = ERR_DUPLICATED_ENTRY;
    } else {
        /* Add the new starbase using the starbase table method */
        starbaseTableAdd(&(object->starbases), starbase, retVal);
    }
}

void getShips(tAppData object, tShipTable *result) {
    *result = object.ships;	
}

void getShip(tAppData object, tShipId id, tShip *ship, tError *retVal) {
    
    int i;
    *retVal = OK;
    
    /* Check if there is a ship with this id */
    i = shipTableFind(object.ships, id);
    if (i!=NO_SHIP) {
        shipCpy(ship,object.ships.table[i]);
    } else {
        *retVal = ERR_ENTRY_NOT_FOUND;
    }
}

void addShip(tAppData *object, tShip ship, tError *retVal) 
{
    *retVal = OK;
    tShip tmpShip;
    
    /* Check if there is another ship with the same id */
    getShip(*object, ship.id, &tmpShip, retVal);
    if(*retVal==OK) {
        *retVal = ERR_DUPLICATED_ENTRY;
    } else {
        /* Add the new ship using the ship table method */
        shipTableAdd(&(object->ships), ship, retVal);
    }
}

void removeShip(tAppData *object, tShip ship, tError *retVal) 
{	
    *retVal = OK;
    
    if (isShipInAnyStarbase( object->starbases, ship.id))
        *retVal = ERR_SHIP_IN_STARBASE;
    else if (isShipInAnyMission( object->missions, ship.id))
        *retVal = ERR_SHIP_IN_MISSION;
    else {
        /* Call the method from the ships table*/
        shipTableDel(&(object->ships), ship);        
    }
}


bool isShipInHangar( tHangar hangar, tShipId shipId )
{
    //Var declaration and init
    bool found= false;
    int i = 0;
/********************** PR4 - EX3A *****************/
    //Iterates hangars
    while(i < hangar.nShips && !found) {
        //If same id found = true
        if (hangar.shipsId[i] == shipId) {
            found = true;
        }
        i++;
    }

/***************************************************/
    return found;
}


bool isShipInLevel( tLevel level, tShipId shipId )
{
    //Var declaration and init
    bool found= false;
    int i = 0;
/********************** PR4 - EX3B *****************/
    //Iterates hangars
    while(i < level.hangars.nHangars && !found) {
        //If ship found in hangar
        found = isShipInHangar(level.hangars.table[i], shipId);
        i++;
    }
/***************************************************/
    return found;
}


bool isShipInStarbase( tStarbase starbase, tShipId shipId )
{
    //Var declaration and init
    bool found= false;
    int i = 0;
/********************** PR4 - EX3C *****************/
    //Iterates levels
    while(i  < starbase.levels.nLevels && !found) {
        //If ship found in level
        found = isShipInLevel(starbase.levels.table[i], shipId);
        i++;
    }

/***************************************************/
    return found;
}

bool isShipInAnyStarbase( tStarbaseTable starbases, tShipId shipId )
{
    //Var declaration and init
    bool found= false;
    int i = 0;
    
/********************** PR4 - EX3D *****************/
    //Iterates starbases
    while(i < starbases.nStarbases && !found) {
        //if ship found in starbase
        found = isShipInStarbase(starbases.table[i], shipId);
        i++;
    }
 
/***************************************************/
    return found;
}


bool isShipInMission( tMission mission, tShipId shipId )
{
    bool found = false;
#ifdef TYPEDEF_COMPLETED
    int i= 0;
 
    while (i < mission.shipsNeed && !found)
    {
        found = mission.assignedShipsInfo[i].assignedShipId == shipId;
        i++;
    }
#endif
    return found;
}


bool isShipInAnyMission( tMissionTable missions, tShipId shipId )
{
    bool found= false;
    int i= 0;
 
    while (i < missions.nMissions && !found)
    {
        found= isShipInMission( missions.table[i], shipId );
        i++;
    }

    return found;
}


bool foundAllShips( int shipsTypesNeeded[SHIPS_TYPES] )
{
    int i;
    bool found = true;

    for (i=0; i < SHIPS_TYPES ; i++)
        found = found && shipsTypesNeeded[i] <= 0;

    return found;
}


int starbaseNumberShipsType(tStarbase starbase, tShipType shipType)
{
    int nShips = 0;
    int i, j;

    for (i=0; i < starbase.levels.nLevels ; i++){
        for (j=0; j < starbase.levels.table[i].hangars.nHangars ; j++){
            if (starbase.levels.table[i].hangars.table[j].hangarType == SHIPS &&
                starbase.levels.table[i].hangars.table[j].hangarShipType == shipType)
                nShips = nShips + starbase.levels.table[i].hangars.table[j].nShips;
        }
    }

    return nShips;
}



void getMission(tAppData object, tMissionId id, tMission *mission, tError *retVal)
{
    
    int i;
    *retVal = OK;
    
    /* Check if there is a ship with this id */
    i = missionTableFind(object.missions, id);
    if (i!=NO_MISSION) {
        missionCpy(mission,object.missions.table[i]);
    } else {
        *retVal = ERR_ENTRY_NOT_FOUND;
    }
 
    
}

void addMission(tAppData *object, tMission mission, tError *retVal)
{
    *retVal = OK;
    tMission tmp;

    /* Check if there is another starbase with the same id */
    getMission(*object, mission.id, &tmp, retVal);
    if(*retVal==OK) {
        *retVal = ERR_DUPLICATED_ENTRY;
    } else {
        /* Add the new mission using the mission table method */
        missionTableAdd(&(object->missions), mission, retVal);
    }
}


bool missionHasAssignedShips( tMissionTable missions, int index )
{
    return missions.table[index].assignedShips != 0;
}



void removeMission(tAppData *object, int index, tError *retVal) 
{	
    *retVal = OK;
    
    if (missionHasAssignedShips( object->missions, index))
        *retVal = ERR_MISSION_ASSIGNED;
    else {
        /* Call the method from the ships table*/
        missionTableDel(&(object->missions), object->missions.table[index].id);        
    }
}


void delShipFromStarbase(tStarbase *starbase, tShipId shipId)
{
    int pLevel, pHangar, pShip, i;
    bool found = false;

    pLevel = 0;
    while ( pLevel < starbase->levels.nLevels && !found){
        pHangar = 0;
        while ( pHangar < starbase->levels.table[pLevel].hangars.nHangars && !found){
            pShip = 0;
            while ( pShip < starbase->levels.table[pLevel].hangars.table[pHangar].nShips && !found){
                found = starbase->levels.table[pLevel].hangars.table[pHangar].shipsId[pShip] == shipId;       
                pShip++; 
            }
            pHangar++;        
        }
        pLevel++;
    }

    /* Shift other ships in hangar table */    
    for( i=pShip-1; i < starbase->levels.table[pLevel-1].hangars.table[pHangar-1].nShips-1; i++) {		
        starbase->levels.table[pLevel-1].hangars.table[pHangar-1].shipsId[i] =     
            starbase->levels.table[pLevel-1].hangars.table[pHangar-1].shipsId[i+1];
    }
    /* Update number of ships in hangar */
    starbase->levels.table[pLevel-1].hangars.table[pHangar-1].nShips--;
}

  
void assignShipsToMission(tMission *mission, tStarbase *starbase, int shipsNeed, tShipType shipType)
{  
    int i,j;
    tAssignedShip infoShip;
    tShipId assignedShipId;
    
    i = 0;
    while ( i < starbase->levels.nLevels && shipsNeed > 0){
        j = 0;
        while ( j < starbase->levels.table[i].hangars.nHangars && shipsNeed > 0){
            if ( starbase->levels.table[i].hangars.table[j].hangarType == SHIPS && 
                 starbase->levels.table[i].hangars.table[j].hangarShipType == shipType){
                while ( starbase->levels.table[i].hangars.table[j].nShips > 0 &&
                        shipsNeed > 0){
                    assignedShipId = starbase->levels.table[i].hangars.table[j].shipsId[0];
                    #ifdef TYPEDEF_COMPLETED    
                    infoShip.assignedShipId = assignedShipId;
                    infoShip.assignedStarbase = starbase->id;
                    infoShip.assignedLevel = starbase->levels.table[i].id;
                    infoShip.assignedHangar = starbase->levels.table[i].hangars.table[j].id;
                    #endif
                    assignedShipCpy(&mission->assignedShipsInfo[mission->assignedShips], infoShip);    
                    mission->assignedShips++;

                    /* Delete ship from starbase */
                    delShipFromStarbase(starbase, assignedShipId);

                    /* Update number of ships needed of this type */
                    shipsNeed--;

                }            
            }
        j++;
        }
    i++;    
    }
    
}



void processMission( tMission *mission, tStarbaseTable *starbases, tError *retVal )
{   
    //Var declaration
    *retVal= OK;
    int shipsToAssign = 0;
    int shipsTypes[SHIPS_TYPES];
    int availableShips;
    int idx;
    tStarbaseTable sectorStarbases;
    
    //Init
    starbaseTableInit(&sectorStarbases);
/******************************** PR4 - EX6 ***************************************/

    //If mission is processed
    if (mission->assignedShips == mission->shipsNeed) {
        *retVal = ERR_MISSION_HAS_SHIPS;
    }else{
        //Make a copy of array to make changes
        for (int i = 0; i < SHIPS_TYPES; i++) {
            shipsTypes[i] = mission->shipsTypes[i];
        }
        //Get start base index
        idx = starbaseTableFind(*starbases, mission->startStarbase);
        //Iterates throught ships types
        for (int j = 0; j < SHIPS_TYPES; j++){
            //Look if we have ships in start base
            availableShips = starbaseNumberShipsType(starbases->table[idx], j+1);
            //if there are ships to assign
            if (availableShips > 0) {
                //Assign ships
                assignShipsToMission(mission, &starbases->table[idx], shipsToAssign, j+1);
                //Discount number of ships
                shipsTypes[j] -= shipsToAssign;
            }
        }
        //If we didn't found all ships in start base look in other bases in sector
        if (!foundAllShips(shipsTypes)) {
            //Filter new bases
            starbaseTableFilterBySector(*starbases, starbases->table[idx].sector, &sectorStarbases);
             //Iterates throught ships types
            for (int j = 0; j < SHIPS_TYPES; j++){
                //Iterates throught sector bases
                for (int i = 0; i < sectorStarbases.nStarbases; i++) {
                    availableShips = starbaseNumberShipsType(sectorStarbases.table[i], j+1);
                    //if there are ships to assign
                    if (availableShips > 0) {
                        //If availables ships are lower than needed ships to assign = needed
                        if (shipsTypes[j] < availableShips) {
                            shipsToAssign = shipsTypes[j];
                        //If availables are higher, assign = available
                        } else {
                            shipsToAssign = availableShips;
                        }
                        //Assign ships to mission
                        assignShipsToMission(mission, &sectorStarbases.table[i], shipsToAssign, j+1);
                        //Discount number of ships
                        shipsTypes[j] -= shipsToAssign;
                    }
                }
            }
        }  
        
        //If not found ships in any starbase    
        if (!foundAllShips(shipsTypes)) {
            *retVal = ERR_CANNOT_PROCESS_MISSION;
            printf("No ships enough in sector. Mission cannot be processed\n");
        }  
    }
    
}


void processAllMissions(tMissionTable *missions, tStarbaseTable *starbases, tError *retVal)
{    
    int i;
    tError retValMis;
    tMission missionAux;
    tStarbaseTable starbaseTableAux;
    
    *retVal = OK;
    
    for (i=0; i < missions->nMissions ; i++){
        /* Copy mission and starbase info */
        missionCpy(&missionAux, missions->table[i]);
        starbaseTableCpy(&starbaseTableAux, *starbases);
        
        retValMis = OK;
        processMission(&missionAux, &starbaseTableAux, &retValMis);
        if(retValMis==OK){
            /* Update info tables */
            missionCpy(&missions->table[i], missionAux);
            starbaseTableCpy(starbases, starbaseTableAux); 
        }
        else{
             printf("Can't process mission %d\n", i+1);
             *retVal = ERR_CANNOT_PROCESS_ALL;
        }
    }
        
}
