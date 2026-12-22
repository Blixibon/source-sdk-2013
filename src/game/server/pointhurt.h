//========= Copyright Valve Corporation, All rights reserved. ============//
#pragma once

const int SF_PHURT_START_ON			= 1;
const int SF_PHURT_HURT_UBER		= 2;

class CPointHurt : public CPointEntity
{
	DECLARE_CLASS( CPointHurt, CPointEntity );

public:
	void	Spawn( void );
	void	Precache( void );
	void	HurtThink( void );
#ifdef EZ
	void	Activate( void );
	void	RadiationThink(void);
	virtual void	TurnOn(CBaseEntity * activator);
#endif

	// Input handlers
	void InputTurnOn(inputdata_t &inputdata);
	void InputTurnOff(inputdata_t &inputdata);
	void InputToggle(inputdata_t &inputdata);
	void InputHurt(inputdata_t &inputdata);

#ifdef MAPBASE
	bool KeyValue( const char *szKeyName, const char *szValue );
#endif
	
	DECLARE_DATADESC();

	int			m_nDamage;
	int			m_bitsDamageType;
	float		m_flRadius;
	float		m_flDelay;
	string_t	m_strTarget;
	EHANDLE		m_pActivator;

#ifdef EZ
	bool		m_bDisabled;
	// Fields for expiration
	float	m_flLifetime;
	float	m_flExpirationTime;
#endif
};

#ifdef EZ
class CPointHurtGoo : public CPointHurt
{
	DECLARE_CLASS( CPointHurtGoo, CPointHurt );

public:
	DECLARE_DATADESC();

	void	Precache( void );

	void	TurnOn( CBaseEntity * activator );

	void	GooParticleThink( void );
};
#endif