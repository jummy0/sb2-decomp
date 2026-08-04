// DecIO.cpp
//

#include "def.h"
#include "decor.h"
#include "misc.h"

void CDecor::GetMissionPath(char* str, int user, int mission, BOOL bUser)
{
	if (bUser)
	{
		sprintf(str, "data\\u%.3d-%.3d.blp", user, mission);
		AddUserPath(str);
	}
	else
	{
		sprintf(str, "data\\world%.3d.blp", mission);
		AddUserPath(str);
	}
}

BOOL CDecor::DeleteMission(int user, int mission, BOOL bUser)
{
	char filename[FILENAME_MAX];

	GetMissionPath(filename, user, mission, bUser);
	remove(filename);
	return TRUE;
}

BOOL CDecor::Write(int gamer, int mission, BOOL bUser)
{
	char filename[FILENAME_MAX];
	DescFile* pBuffer = NULL;
	FILE* file;
	int* blupiDir;
	POINT* blupiPos;
	int nb;
	int i;

	GetMissionPath(filename, gamer, mission, bUser);
	
	file = fopen(filename, "wb");
	if (file == NULL) goto error;
	
	pBuffer = (DescFile*)malloc(sizeof(DescFile));
	if (pBuffer == NULL) goto error;
	memset(pBuffer, 0, sizeof(DescFile));

	pBuffer->majRev = 1;
	pBuffer->minRev = 3;
	*pBuffer->reserve1 = 0;
	pBuffer->posDecor = m_posDecor;
	pBuffer->dimDecor = m_dimDecor;
	pBuffer->music = m_music;
	pBuffer->region = m_region;
	strcpy(pBuffer->name, m_missionTitle);

	for (i = 0; i < MAXTEAM; i++)
	{
		pBuffer->blupiPos[i] = m_blupiStartPos[i];
	}

	for (i = 0; i < MAXTEAM; i++)
	{
		pBuffer->blupiDir[i] = m_blupiStartDir[i];
	}

	nb = fwrite(pBuffer, sizeof(DescFile), 1, file);
	if (nb < 1) goto error;

	nb = fwrite(m_decor, sizeof(Cellule), MAXCELX * MAXCELY, file);
	if (nb < MAXCELX * MAXCELY) goto error;

	nb = fwrite(m_bigDecor, sizeof(Cellule), MAXCELX * MAXCELY, file);
	if (nb < MAXCELX * MAXCELY) goto error;

	nb = fwrite(m_moveObject, sizeof(MoveObject), MAXMOVEOBJECT, file);
	if (nb < MAXMOVEOBJECT) goto error;

	free(pBuffer);
	fclose(file);
	return TRUE;

error: 
	if (pBuffer != NULL) free(pBuffer);
	if (file != NULL) fclose(file);
	return FALSE;
}

BOOL CDecor::Read(int gamer, int mission, BOOL bUser)
{
	char filename[FILENAME_MAX];
	FILE* file;
	DescFile* pBuffer;
	short majRev, minRev;
	int nb;
	int i = 4;

	char debug[100];
	sprintf(debug, "CDecor::Read(%d, %d, %d) start\n", gamer, mission, bUser);
	OutputDebug(debug);

	pBuffer = 0;
	InitDecor();
	GetMissionPath(filename, gamer, mission, bUser);
	
	file = fopen(filename, "rb");
	if (file == NULL) goto error;
	
	pBuffer = (DescFile*)malloc(sizeof(DescFile));
	if (pBuffer == NULL) goto error;

	nb = fread(pBuffer, sizeof(DescFile), 1, file);
	if (nb < 1) goto error;
		
	majRev = pBuffer->majRev;
	minRev = pBuffer->minRev;
	m_posDecor = pBuffer->posDecor;
	m_dimDecor = pBuffer->dimDecor;
	m_music = pBuffer->music;
	m_region = pBuffer->region;
	if (majRev >= 1 && minRev >= 3)
	{
		strcpy(m_missionTitle, pBuffer->name);
	}

	for (i = 0; i < MAXTEAM; i++)
	{
		m_blupiStartPos[i] = pBuffer->blupiPos[i];
		m_blupiStartDir[i] = pBuffer->blupiDir[i];
	}

	nb = fread(m_decor, sizeof(Cellule), MAXCELX * MAXCELY, file);
	if (nb < MAXCELX * MAXCELY) goto error;
	
#if !DREAM_IN_SB2
	for (int x = 0; x < MAXCELX; x++)
	{
		for (int y = 0; y < MAXCELY; y++)
		{
			if (m_decor[x][y].icon >= Object::Dream_1 &&
				m_decor[x][y].icon <= Object::Dream_20)
			{
				m_decor[x][y].icon = Object::KidsSquare_10;
			}
		}
	}
#endif

	if (majRev == 1 && minRev >= 1)
	{
		nb = fread(m_bigDecor, sizeof(Cellule), MAXCELX * MAXCELY, file);
		if (nb < MAXCELX * MAXCELY) goto error;
	}

	memset(m_moveObject, 0, sizeof(MoveObject) * MAXMOVEOBJECT);
	if (majRev == 1 && minRev >= 2)
	{
		nb = fread(m_moveObject, sizeof(MoveObject), MAXMOVEOBJECT, file);
		if (nb < MAXMOVEOBJECT) goto error;
	}
	else
	{
		nb = fread(m_moveObject, sizeof(MoveObject), MAXMOVEOBJECT / 2, file);
		if (nb < MAXMOVEOBJECT / 2) goto error;
	}

	free(pBuffer);
	fclose(file);
	OutputDebug("CDecor::Read awesome\n");
	return TRUE;
error:
	OutputDebug("CDecor::Read error\n");
	if (pBuffer != NULL) free(pBuffer);
	if (file != NULL) fclose(file);
	InitDecor();
	return FALSE;
}

BOOL CDecor::SomethingMissionPath(int gamer, int mission, BOOL bUser)
{
	return FALSE; 
}

BOOL CDecor::CurrentWrite(int gamer, int mission, BOOL bUser)
{
	char filename[MAX_PATH];
	FILE* file = NULL;
	DescGameFile* pBuffer = NULL;
	int nb, i, x, y;
	int majRev, minRev;

	sprintf(filename, "data\\s%.3d-%.3d.blp", gamer, mission);
	AddUserPath(filename);

	file = fopen(filename, "wb");
	if (file == NULL) goto error;

	pBuffer = (DescGameFile*)malloc(sizeof(DescGameFile));
	if (pBuffer == NULL) goto error;

	memset(pBuffer, 0, sizeof(DescGameFile));
	pBuffer->lg = sizeof(DescGameFile);
	pBuffer->majRev = 1;
	pBuffer->minRev = 4;
	pBuffer->reseve1[0] = 0;
	memcpy(pBuffer->decor, m_decor, sizeof(pBuffer->decor));
	memcpy(pBuffer->bigDecor, m_bigDecor, sizeof(pBuffer->bigDecor));
	memcpy(pBuffer->balleTraj, m_balleTraj, sizeof(pBuffer->balleTraj));
	memcpy(pBuffer->moveTraj, m_moveTraj, sizeof(pBuffer->moveTraj));
	memcpy(pBuffer->moveObject, m_moveObject, sizeof(pBuffer->moveObject));
	pBuffer->posDecor = m_posDecor;
	pBuffer->dimDecor = m_dimDecor;
	pBuffer->phase = m_phase;
	pBuffer->term = m_term;
	pBuffer->music = m_music;
	pBuffer->region = m_region;
	pBuffer->time = m_time;
	memcpy(pBuffer->missionTitle, m_missionTitle, sizeof(pBuffer->missionTitle));
	pBuffer->nbRankCaisse = m_nbRankCaisse;
	memcpy(pBuffer->rankCaisse, m_rankCaisse, sizeof(pBuffer->rankCaisse));
	pBuffer->nbLinkCaisse = m_nbLinkCaisse;
	memcpy(pBuffer->linkCaisse, m_linkCaisse, sizeof(pBuffer->linkCaisse));
	pBuffer->blupiPos = m_blupiPos;
	pBuffer->blupiValidPos = m_blupiValidPos;
	pBuffer->blupiAction = m_blupiAction;
	pBuffer->blupiDir = m_blupiDir;
	pBuffer->blupiPhase = m_blupiPhase;
	pBuffer->blupiVitesse = m_blupiVitesse;
	pBuffer->blupiIcon = m_blupiIcon;
	pBuffer->blupiSec = m_blupiSec;
	pBuffer->blupiChannel = m_blupiChannel;
	pBuffer->blupiVector = m_blupiVector;
	pBuffer->blupiTransport = m_blupiTransport;
	pBuffer->blupiFocus = m_blupiFocus;
	pBuffer->blupiAir = m_blupiAir;
	pBuffer->blupiHelico = m_blupiHelico;
	pBuffer->blupiOver = m_blupiOver;
	pBuffer->blupiJeep = m_blupiJeep;
	pBuffer->blupiTank = m_blupiTank;
	pBuffer->blupiSkate = m_blupiSkate;
	pBuffer->blupiNage = m_blupiNage;
	pBuffer->blupiSurf = m_blupiSurf;
	pBuffer->blupiVent = m_blupiVent;
	pBuffer->blupiSuspend = m_blupiSuspend;
	pBuffer->blupiJumpAie = m_blupiJumpAie;
	pBuffer->blupiShield = m_blupiShield;
	pBuffer->blupiPower = m_blupiPower;
	pBuffer->blupiCloud = m_blupiCloud;
	pBuffer->blupiHide = m_blupiHide;
	pBuffer->blupiInvert = m_blupiInvert;
	pBuffer->blupiBalloon = m_blupiBalloon;
	pBuffer->blupiEcrase = m_blupiEcrase;
	pBuffer->blupiPosHelico = m_blupiPosHelico;
	pBuffer->blupiPosMagic = m_blupiPosMagic;
	pBuffer->blupiRestart = m_blupiRestart;
	pBuffer->blupiFront = m_blupiFront;
	pBuffer->blupiBullet = m_blupiBullet;
	pBuffer->blupiCle = m_blupiCle;
	pBuffer->blupiPerso = m_blupiPerso;
	pBuffer->blupiDynamite = m_blupiDynamite;
	pBuffer->blupiNoBarre = m_blupiNoBarre;
	pBuffer->blupiTimeShield = m_blupiTimeShield;
	pBuffer->blupiTimeFire = m_blupiTimeFire;
	pBuffer->blupiTimeNoAsc = m_blupiTimeNoAsc;
	pBuffer->blupiTimeOuf = m_blupiTimeOuf;
	pBuffer->blupiActionOuf = m_blupiActionOuf;
	pBuffer->blupiFifoNb = m_blupiFifoNb;
	memcpy(pBuffer->blupiFifoPos, m_blupiFifoPos, sizeof(pBuffer->blupiFifoPos));
	memcpy(pBuffer->blupiStartPos, m_blupiStartPos, sizeof(pBuffer->blupiStartPos));
	pBuffer->blupiStartDir[0] = m_blupiStartDir[0];
	pBuffer->blupiStartDir[1] = m_blupiStartDir[1];
	pBuffer->blupiStartDir[2] = m_blupiStartDir[2];
	pBuffer->blupiStartDir[3] = m_blupiStartDir[3];
	pBuffer->jaugeHide[0] = m_jauges[0].GetHide();
	pBuffer->jaugeHide[1] = m_jauges[1].GetHide();
	pBuffer->jaugeType[0] = m_jauges[0].GetType();
	pBuffer->jaugeType[1] = m_jauges[1].GetType();
	pBuffer->jaugeLevel[0] = m_jauges[0].GetLevel();
	pBuffer->jaugeLevel[1] = m_jauges[1].GetLevel();
	pBuffer->blupiLevel = m_blupiLevel;
	pBuffer->energyUnused = m_blupiEnergyUnused;
	pBuffer->playHelicoHigh = m_bHelicoMarch;
	pBuffer->playHelicoLow = m_bHelicoStop;
	pBuffer->playJeepHigh = m_bJeepMarch;
	pBuffer->playJeepLow = m_bJeepStop;
	pBuffer->bFoundCle = m_bFoundCle;
	pBuffer->bPrivate = m_bPrivate;
	pBuffer->bCheatDoors = m_bCheatDoors;
	pBuffer->bSuperBlupi = m_bSuperBlupi;
	pBuffer->bDrawSecret = m_bDrawSecret;
	pBuffer->bJoystick = m_bJoystick;
	pBuffer->mission = m_mission;
	memcpy(pBuffer->doors, m_doors, sizeof(pBuffer->doors));
	pBuffer->nbVies = m_nbVies;
	pBuffer->nbTresor = m_nbTresor;
	pBuffer->totalTresor = m_totalTresor;
	pBuffer->goalPhase = m_goalPhase;
	pBuffer->scrollFollow = m_scrollFollow;
	pBuffer->scrollPoint = m_scrollPoint;
	pBuffer->scrollAdd = m_scrollAdd;
	pBuffer->voyageIcon = m_voyageIcon;
	pBuffer->voyageChannel = m_voyageChannel;
	pBuffer->voyagePhase = m_voyagePhase;
	pBuffer->voyageTotal = m_voyageTotal;
	pBuffer->voyageStart = m_voyageStart;
	pBuffer->voyageEnd = m_voyageEnd;
	pBuffer->decorAction = m_decorAction;
	pBuffer->decorPhase = m_decorPhase;

	if (fwrite(pBuffer, sizeof(DescGameFile), 1, file) >= 1)
	{
		free(pBuffer);
		fclose(file);
		return TRUE;
	}

error:
	if (pBuffer != NULL) free(pBuffer);
	if (file != NULL) fclose(file);
	return FALSE;

}

BOOL CDecor::CurrentRead(int gamer, int mission, int *pMission, BOOL *pbPrivate)
{
	char filename[MAX_PATH];
	FILE* file = NULL;
	DescGameFile* pBuffer = NULL;
	int majRev, minRev;
	int nb, i, x, y;

	sprintf(filename, "data\\s%.3d-%.3d.blp", gamer, mission);
	AddUserPath(filename);

	file = fopen(filename, "rb");
	if (file == NULL) goto error;

	pBuffer = (DescGameFile*)malloc(sizeof(DescGameFile));
	if (pBuffer == NULL) goto error;

	nb = fread(pBuffer, sizeof(DescGameFile), 1, file);
	if (nb < 1 || pBuffer->lg != sizeof(DescGameFile)) goto error;

	majRev = pBuffer->majRev;
	minRev = pBuffer->minRev;
	memcpy(m_decor, pBuffer->decor, sizeof(m_decor));
	memcpy(m_bigDecor, pBuffer->bigDecor, sizeof(m_bigDecor));

	if (minRev < 3)
	{
		FlushBalleTraj();
	}
	else
	{
		memcpy(m_balleTraj, pBuffer->balleTraj, sizeof(m_balleTraj));
	}

	if (minRev < 4)
	{
		FlushMoveTraj();
	}
	else
	{
		memcpy(m_moveTraj, pBuffer->moveTraj, sizeof(m_moveTraj));
	}

	memcpy(m_moveObject, pBuffer->moveObject, sizeof(m_moveObject));
	m_posDecor = pBuffer->posDecor;
	m_dimDecor = pBuffer->dimDecor;
	m_phase = pBuffer->phase;
	m_term = pBuffer->term;
	m_music = pBuffer->music;
	m_region = pBuffer->region;
	m_time = pBuffer->time;
	memcpy(m_missionTitle, pBuffer->missionTitle, sizeof(m_missionTitle));
	m_nbRankCaisse = pBuffer->nbRankCaisse;
	memcpy(m_rankCaisse, pBuffer->rankCaisse, sizeof(m_rankCaisse));
	memcpy(m_linkCaisse, pBuffer->linkCaisse, sizeof(m_linkCaisse));
	m_blupiPos = pBuffer->blupiPos;
	m_blupiValidPos = pBuffer->blupiValidPos;
	m_blupiAction = pBuffer->blupiAction;
	m_blupiDir = pBuffer->blupiDir;
	m_blupiPhase = pBuffer->blupiPhase;
	m_blupiVitesse = pBuffer->blupiVitesse;
	m_blupiIcon = pBuffer->blupiIcon;
	m_blupiSec = pBuffer->blupiSec;
	m_blupiChannel = pBuffer->blupiChannel;
	m_blupiVector = pBuffer->blupiVector;
	m_blupiTransport = pBuffer->blupiTransport;
	m_blupiFocus = pBuffer->blupiFocus;
	m_blupiAir = pBuffer->blupiAir;
	m_blupiHelico = pBuffer->blupiHelico;
	m_blupiOver = pBuffer->blupiOver;
	m_blupiJeep = pBuffer->blupiJeep;
	m_blupiTank = pBuffer->blupiTank;
	m_blupiSkate = pBuffer->blupiSkate;
	m_blupiNage = pBuffer->blupiNage;
	m_blupiSurf = pBuffer->blupiSurf;
	m_blupiVent = pBuffer->blupiVent;
	m_blupiSuspend = pBuffer->blupiSuspend;
	m_blupiJumpAie = pBuffer->blupiJumpAie;
	m_blupiShield = pBuffer->blupiShield;
	m_blupiPower = pBuffer->blupiPower;
	m_blupiCloud = pBuffer->blupiCloud;
	m_blupiHide = pBuffer->blupiHide;
	m_blupiInvert = pBuffer->blupiInvert;
	m_blupiBalloon = pBuffer->blupiBalloon;
	m_blupiEcrase = pBuffer->blupiEcrase;
	m_blupiPosHelico = pBuffer->blupiPosHelico;
	m_blupiPosMagic = pBuffer->blupiPosMagic;
	m_blupiRestart = pBuffer->blupiRestart;
	m_blupiFront = pBuffer->blupiFront;
	m_blupiBullet = pBuffer->blupiBullet;
	m_blupiCle = pBuffer->blupiCle;
	m_blupiPerso = pBuffer->blupiPerso;
	m_blupiDynamite = pBuffer->blupiDynamite;
	m_blupiNoBarre = pBuffer->blupiNoBarre;
	m_blupiTimeShield = pBuffer->blupiTimeShield;
	m_blupiTimeFire = pBuffer->blupiTimeFire;
	m_blupiTimeNoAsc = pBuffer->blupiTimeNoAsc;
	m_blupiTimeOuf = pBuffer->blupiTimeOuf;
	m_blupiActionOuf = pBuffer->blupiActionOuf;
	m_blupiFifoNb = pBuffer->blupiFifoNb;
	memcpy(m_blupiFifoPos, pBuffer->blupiFifoPos, sizeof(m_blupiFifoPos));
	memcpy(m_blupiStartPos, pBuffer->blupiStartPos, sizeof(m_blupiStartPos));
	memcpy(m_blupiStartDir, pBuffer->blupiStartDir, sizeof(m_blupiStartDir));
	for (int i = 0; i < 2; i++) {
		m_jauges[i].SetHide(pBuffer->jaugeHide[i]);
		m_jauges[i].SetType(pBuffer->jaugeType[i]);
		m_jauges[i].SetLevel(pBuffer->jaugeLevel[i]);
	}
	m_blupiLevel = pBuffer->blupiLevel;
	m_blupiEnergyUnused = pBuffer->energyUnused;
	m_bHelicoMarch = pBuffer->playHelicoHigh;
	m_bHelicoStop = pBuffer->playHelicoLow;
	m_bJeepMarch = pBuffer->playJeepHigh;
	m_bJeepStop = pBuffer->playJeepLow;
	m_bFoundCle = pBuffer->bFoundCle;
	m_bPrivate = pBuffer->bPrivate;
	m_bCheatDoors = pBuffer->bCheatDoors;
	m_bSuperBlupi = pBuffer->bSuperBlupi;
	m_bDrawSecret = pBuffer->bDrawSecret;
	m_bJoystick = pBuffer->bJoystick;
	m_mission = pBuffer->mission;
	memcpy(m_doors, pBuffer->doors, sizeof(m_doors));
	m_scrollFollow = pBuffer->scrollFollow;
	m_scrollPoint = pBuffer->scrollPoint;
	m_scrollAdd = pBuffer->scrollAdd;
	m_voyageIcon = pBuffer->voyageIcon;
	m_voyageChannel = pBuffer->voyageChannel;
	m_voyagePhase = pBuffer->voyagePhase;
	m_voyageTotal = pBuffer->voyageTotal;
	m_voyageStart = pBuffer->voyageStart;
	m_voyageEnd = pBuffer->voyageEnd;
	m_decorAction = pBuffer->decorAction;
	m_decorPhase = pBuffer->decorPhase;
	*pbPrivate = m_bPrivate;
	*pMission = m_mission;

	free(pBuffer);
	fclose(file);
	return TRUE;

error:
	if (pBuffer != NULL) free(pBuffer);
	if (file != NULL) fclose(file);
	return FALSE;
}

BOOL CDecor::FileExist(int gamer, int rank, char* name)
{
	char filename[MAX_PATH];
	char temp[100];
	FILE* file = NULL;
	DescGameFile* pBuffer = NULL;
	int majRev, minRev;
	int nb, i, x, y;
	int open = 0;

	sprintf(filename, "data\\s%.3d-%.3d.blp", gamer, rank);
	AddUserPath(filename);
	file = fopen(filename, "rb");
	if (file == NULL) goto error;

	pBuffer = (DescGameFile*)malloc(sizeof(DescGameFile));
	if (pBuffer == NULL) goto error;

	nb = fread(pBuffer, sizeof(DescGameFile), 1, file);
	if (nb < 1 || pBuffer->lg != sizeof(DescGameFile)) goto error;

	for (int i = 0; i < sizeof(pBuffer->doors); i++)
	{
		if (pBuffer->doors[i] == 0) open++;
	}

	if (pBuffer->bPrivate)
	{
		LoadString(0x111, temp, 100);
		sprintf(name, temp, pBuffer->mission, pBuffer->nbTresor, pBuffer->totalTresor);
	}
	else
	{
		int mission = pBuffer->mission;
		if (mission == 99)
		{
			LoadString(0x11c, temp, 100);
			sprintf(name, temp, pBuffer->nbVies, pBuffer->nbTresor, pBuffer->totalTresor);
		}
		else if (mission >= 99)
		{
			LoadString(0x11d, temp, 100);
			sprintf(name, temp, pBuffer->mission, open, pBuffer->nbVies, pBuffer->nbTresor, pBuffer->totalTresor);
		}
		else
		{
			LoadString(mission / 10 + 274, temp, 100);
			sprintf(name, temp, pBuffer->mission % 10, open, pBuffer->nbVies, pBuffer->nbTresor, pBuffer->totalTresor);
		}
	}

	free(pBuffer);
	fclose(file);
	return TRUE;

error:
	if (pBuffer != NULL) free(pBuffer);
	if (file != NULL) fclose(file);
	return FALSE;
}
