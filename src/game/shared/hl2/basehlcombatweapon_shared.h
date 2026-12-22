//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: 
//
//=============================================================================//

#include "basecombatweapon_shared.h"
#include "hl2_weapon_parse.h"

#ifndef BASEHLCOMBATWEAPON_SHARED_H
#define BASEHLCOMBATWEAPON_SHARED_H
#ifdef _WIN32
#pragma once
#endif

#if defined( CLIENT_DLL )
#define CBaseHLCombatWeapon C_BaseHLCombatWeapon
#endif

#if defined(HL2_DLL) || defined(HL2MP) // HL2MP is effectively used here as "present on client in MP"
#define USE_BACKUP_WEAPON_ACTIVITIES 1
#endif

#ifdef EZ

// Message for manually triggered muzzle flashes (projtex only)
#define	BASEHLWEAPON_MUZZLE_FLASH_CUSTOM	1

#ifdef CLIENT_DLL
class CMuzzleFlashLightEffect;
struct dlight_t;
#endif

#endif

class CBaseHLCombatWeapon : public CBaseCombatWeapon
{
#if !defined( CLIENT_DLL )
#ifndef _XBOX
	DECLARE_DATADESC();
#else
protected:
	DECLARE_DATADESC();
private:
#endif
#endif

	DECLARE_CLASS( CBaseHLCombatWeapon, CBaseCombatWeapon );
public:
	DECLARE_NETWORKCLASS();
	DECLARE_PREDICTABLE();
#ifdef MAPBASE_VSCRIPT
	DECLARE_ENT_SCRIPTDESC();
#endif

	virtual bool	WeaponShouldBeLowered( void );

			bool	CanLower();
	virtual bool	Ready( void );
	virtual bool	Lower( void );
	virtual bool	Deploy( void );
	virtual bool	Holster( CBaseCombatWeapon *pSwitchingTo );
	virtual void	WeaponIdle( void );

	virtual void	AddViewmodelBob( CBaseViewModel *viewmodel, Vector &origin, QAngle &angles );
	virtual	float	CalcViewmodelBob( void );

	virtual Vector	GetBulletSpread( WeaponProficiency_t proficiency );
	virtual float	GetSpreadBias( WeaponProficiency_t proficiency );

	virtual const	WeaponProficiencyInfo_t *GetProficiencyValues();
	static const	WeaponProficiencyInfo_t *GetDefaultProficiencyValues();

	virtual void	ItemHolsterFrame( void );

#ifdef MAPBASE
	virtual WeaponClass_t	WeaponClassify();
	static WeaponClass_t	WeaponClassFromString( const char *str );

	virtual bool		SupportsBackupActivity( Activity activity );
	static acttable_t	*GetDefaultBackupActivityList( acttable_t *pTable, int &actCount );

	virtual const char *GetViewModel( int viewmodelindex = 0 ) const;
	virtual float	GetViewmodelFOVOverride() const;
	float			GetBobScale() const;
	float			GetSwayScale() const;
	float			GetSwaySpeedScale() const;
	virtual bool	CanBePickedUpByNPCs( void );
	virtual bool	UsesHands( void ) const;
#endif

#ifdef EZ
	virtual bool		IsSilenced() const { return false; }

#ifdef CLIENT_DLL
	// Muzzle flashes
	virtual void		Simulate();
	virtual void		UpdateOnRemove();
	virtual void		ReceiveMessage( int classID, bf_read &msg );
	virtual void		ProcessMuzzleFlashEvent();
	virtual void		GetMuzzleFlashData( Color &clr, float &flDuration, float &flFOV );
#else
	// Custom muzzle flash (projtex only)
	void				DispatchCustomMuzzleFlash( const Color &clr, float flDuration, float flFOV );
#endif

#endif

#ifdef EZ2
	//
	// Dual wielding
	//
	virtual void		ItemPostFrame( void );
	
	virtual CHudTexture const	*GetSpriteActive( void ) const;
	virtual CHudTexture const	*GetSpriteInactive( void ) const;

	virtual bool			CanDualWield() const { return false; }
	virtual bool			DualWieldOverridesSecondary() const { return true; }
	bool					IsDualWielding() const { return m_hLeftHandGun != NULL; }

	CBaseAnimating			*GetLeftHandGun() const { return m_hLeftHandGun; }
	void					SetLeftHandGun( CBaseAnimating *pGun ) { m_hLeftHandGun = pGun; }
	
	int GetMaxClip1( void ) const
	{
		return IsDualWielding() ? BaseClass::GetMaxClip1() * 2 : BaseClass::GetMaxClip1();
	}
	int GetDefaultClip1( void ) const
	{
		return IsDualWielding() ? BaseClass::GetDefaultClip1() * 2 : BaseClass::GetDefaultClip1();
	}

#ifdef GAME_DLL
	virtual void		Operator_HandleAnimEvent( animevent_t *pEvent, CBaseCombatCharacter *pOperator );
	virtual void		FireNPCPrimaryAttack( CBaseCombatCharacter *pOperator, Vector &vecShootOrigin, Vector &vecShootDir ) {}
	virtual Activity	ActivityOverride( Activity baseAct, bool *pRequired );

	virtual void		Drop( const Vector &vecVelocity );

	CBaseAnimating			*CreateLeftHandGun();
	void					InputCreateLeftHandGun( inputdata_t &inputdata );
	void					InputSetLeftHandGun( inputdata_t &inputdata );

protected:

	CNetworkHandle( CBaseAnimating, m_hLeftHandGun );

private:

	static acttable_t m_dual_acttable[];

public:
#else
	CHandle<C_BaseAnimating>	m_hLeftHandGun;
#endif
#endif

#if defined(EZ) && defined(CLIENT_DLL)
	CMuzzleFlashLightEffect *m_pMuzzleFlashLight = NULL;
	dlight_t *m_pMuzzleFlashDLight;
#endif

#ifdef MAPBASE_VSCRIPT
	int				ScriptWeaponClassify() { return WeaponClassify(); }
#endif

	// Get HL2 weapon specific weapon data.
	CHL2WeaponInfo const	&GetHL2WpnData() const;

	int				m_iPrimaryAttacks;		// # of primary attacks performed with this weapon
	int				m_iSecondaryAttacks;	// # of secondary attacks performed with this weapon

protected:

	bool			m_bLowered;			// Whether the viewmodel is raised or lowered
	float			m_flRaiseTime;		// If lowered, the time we should raise the viewmodel
	float			m_flHolsterTime;	// When the weapon was holstered
};

inline CBaseHLCombatWeapon *ToHLCombatWeapon( CBaseCombatWeapon *pWeapon )
{
	return dynamic_cast<CBaseHLCombatWeapon *>(pWeapon);
}

inline WeaponClass_t WeaponClassify( CBaseCombatWeapon *pWeapon )
{
	CBaseHLCombatWeapon *pHLWeapon = ToHLCombatWeapon( pWeapon );
	if ( pHLWeapon )
		return pHLWeapon->WeaponClassify();
	return WEPCLASS_INVALID;
}

#endif // BASEHLCOMBATWEAPON_SHARED_H
