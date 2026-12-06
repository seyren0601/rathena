// Copyright (c) rAthena Dev Teams - Licensed under GNU GPL
// For more information, see LICENCE in the main folder

#include "roundtrip.hpp"

#include <cstdlib>

#include <config/core.hpp>

#include "map/battle.hpp"
#include "map/clif.hpp"
#include "map/map.hpp"
#include "map/status.hpp"
#include "map/unit.hpp"

#ifndef RENEWAL
// [Rebellion] Round Trip hits a box in front of the shooter instead of a square around them:
// 5 cells wide (shooter in the middle) and 10 cells long in the facing direction.
static constexpr int32 ROUND_TRIP_LENGTH = 10;
static constexpr int32 ROUND_TRIP_HALF_WIDTH = 2;

static int32 skill_round_trip_area_sub(block_list* bl, va_list ap) {
	block_list* src = va_arg(ap, block_list*);
	int32 dir = va_arg(ap, int32);
	uint16 skill_id = static_cast<uint16>(va_arg(ap, int32));
	uint16 skill_lv = static_cast<uint16>(va_arg(ap, int32));
	t_tick tick = va_arg(ap, t_tick);
	int32 flag = va_arg(ap, int32);

	int32 ux = dirx[dir];
	int32 uy = diry[dir];
	int32 dx = bl->x - src->x;
	int32 dy = bl->y - src->y;
	// Distance along the facing direction and sideways from it.
	// Diagonal directions are measured in diagonal steps, matching RO's cell distance.
	int32 scale = (ux != 0 && uy != 0) ? 2 : 1;
	int32 along = (dx * ux + dy * uy) / scale;
	int32 side = std::abs(dx * uy - dy * ux) / scale;

	if (along < 0 || along > ROUND_TRIP_LENGTH || side > ROUND_TRIP_HALF_WIDTH)
		return 0;

	if (battle_check_target(src, bl, flag) <= 0)
		return 0;

	skill_area_temp[2]++;
	return skill_castend_damage_id(src, bl, skill_id, skill_lv, tick, flag);
}
#endif

// RL_R_TRIP
SkillRoundTrip::SkillRoundTrip() : SkillImplRecursiveDamageSplash(RL_R_TRIP) {
}

void SkillRoundTrip::calculateSkillRatio(const Damage *wd, const block_list *src, const block_list *target, uint16 skill_lv, int32 &skillratio, int32 mflag) const {
#ifdef RENEWAL
	skillratio += -100 + 350 * skill_lv;
	RE_LVL_DMOD(100);
#else
	// [Rebellion] Pre-renewal scale: 140% .. 300%
	skillratio += -100 + 100 + 40 * skill_lv;
#endif
}

void SkillRoundTrip::castendNoDamageId(block_list *src, block_list *target, uint16 skill_lv, t_tick tick, int32& flag) const {
	clif_skill_nodamage(src,*target,getSkillId(),skill_lv);
	skill_castend_damage_id(src, target, getSkillId(), skill_lv, tick, flag);
}

#ifndef RENEWAL
void SkillRoundTrip::splashSearch(block_list* src, block_list* target, uint16 skill_lv, t_tick tick, int32 flag) const {
	int32 dir = unit_getdir(src);

	// Search the bounding square of the box, then keep only the cells inside it
	map_foreachinrange(skill_round_trip_area_sub, src, ROUND_TRIP_LENGTH + 1, BL_CHAR, src, dir, static_cast<int32>(getSkillId()), static_cast<int32>(skill_lv), tick, flag | BCT_ENEMY | SD_SPLASH | 1);
}
#endif


// RL_R_TRIP_PLUSATK
SkillRoundTripPlusAttack::SkillRoundTripPlusAttack() : SkillImpl(RL_R_TRIP_PLUSATK) {
}

void SkillRoundTripPlusAttack::calculateSkillRatio(const Damage *wd, const block_list *src, const block_list *target, uint16 skill_lv, int32 &base_skillratio, int32 mflag) const {
#ifdef RENEWAL
	base_skillratio += -100 + 300 + 300 * skill_lv;
#else
	// [Rebellion] Extra hit when the knockback is blocked (target slammed into a wall): 180% .. 300%
	base_skillratio += -100 + 150 + 30 * skill_lv;
#endif
}
