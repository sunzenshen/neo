//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose:
//
//=============================================================================//

#ifndef NEO_WEAPON_PARSE_H
#define NEO_WEAPON_PARSE_H
#ifdef _WIN32
#pragma once
#endif

#include "hl2mp_weapon_parse.h"
#include "utlvector.h"

enum ReloadPhase_t
{
	RELOAD_PHASE_NONE = 0,
	RELOAD_PHASE_UNLOADED,
	RELOAD_PHASE_LOADED,
	RELOAD_PHASE_CYCLED,

	RELOAD_PHASE_COUNT
};

static constexpr int RELOAD_PHASE_BITS = 2;
static_assert((1 << RELOAD_PHASE_BITS) >= RELOAD_PHASE_COUNT, "RELOAD_PHASE_BITS cannot hold every phase");
static constexpr int RELOAD_PHASE_TABLES_MAX = 12;
// The table index needs a sign bit for the no-table sentinel.
static constexpr int RELOAD_PHASE_TABLE_BITS = 5;
static_assert((1 << (RELOAD_PHASE_TABLE_BITS - 1)) >= RELOAD_PHASE_TABLES_MAX, "RELOAD_PHASE_TABLE_BITS cannot hold every table index");
static constexpr int RELOAD_PHASE_ROWS_MAX = RELOAD_PHASE_COUNT - 1;
static constexpr int RELOAD_SOUND_NAME_MAX = 64;
static constexpr int RELOAD_SEQUENCE_NAME_MAX = 32;
// A phase can trigger separate sounds for the magazine insertion and tap.
static constexpr int RELOAD_SOUNDS_PER_ROW = 3;

struct ReloadSoundPiece_t
{
	float flAt;	// seconds from the sequence start
	char szName[RELOAD_SOUND_NAME_MAX];
};

struct ReloadPhaseRow_t
{
	ReloadPhase_t phase;
	float flAmmo;	// seconds from the sequence start
	ReloadSoundPiece_t sounds[RELOAD_SOUNDS_PER_ROW];
	char szResume[RELOAD_SEQUENCE_NAME_MAX];	// empty: nothing resumes from this phase
};

struct ReloadPhaseTable_t
{
	char szSequence[RELOAD_SEQUENCE_NAME_MAX];
	int iNumRows;
	ReloadPhaseRow_t rows[RELOAD_PHASE_ROWS_MAX];
};

//--------------------------------------------------------------------------------------------------------
class CNEOWeaponInfo : public CHL2MPSWeaponInfo
{
public:
	DECLARE_CLASS_GAMEROOT( CNEOWeaponInfo, CHL2MPSWeaponInfo );

	CNEOWeaponInfo();

	virtual void Parse( ::KeyValues *pKeyValuesData, const char *szWeaponName );

	int		m_iBullets;
	float	m_flCycleTime;
	float	m_flReloadReadyBeforeEnd;
	CUtlVector<ReloadPhaseTable_t> m_reloadTables;
	char	szViewModel2[MAX_WEAPON_STRING];		// Team 2 (NSF) wep vm
	char	szBulletCharacter[MAX_BULLET_CHARACTER];// character used to display ammunition in current clip
	char	szDeathIcon[MAX_BULLET_CHARACTER];
	float	m_flPenetration;
	bool	m_bDropOnDeath;
	int		iAimFOV;

	float	m_flVMFov;
	Vector	m_vecVMPosOffset;
	QAngle	m_angVMAngOffset;

	float	m_flVMAimFov;
	Vector	m_vecVMAimPosOffset;
	QAngle	m_angVMAimAngOffset;

	// The ADS pose ("AimOffset" block). m_bHasAds: the block says "enabled" "1", so the weapon takes part in ADS.
	bool	m_bHasAds;
	float	m_flVMAdsFov;
	Vector	m_vecVMAdsPosOffset;
	QAngle	m_angVMAdsAngOffset;

	// Per-weapon multipliers on the cl_neo_ads_recoil_* scales ("AdsRecoil" block).
	float	m_flAdsRecoilVertical;
	float	m_flAdsRecoilSide;
	float	m_flAdsRecoilBack;
	float	m_flAdsRecoilMaxDist;	// <= 0: use cl_neo_ads_recoil_max_dist
	float	m_flAdsRecoilMaxAngle;	// <= 0: use cl_neo_ads_recoil_max_angle

	int FindReloadTable(const char *pszSequence) const;

private:
	void ParseReloadPhases(::KeyValues *pBlock);
};


#endif // NEO_WEAPON_PARSE_H
