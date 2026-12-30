// CSkillTypeBaseInfo (SkillTypeBaseInfo.obj): makes every skill type and names it. The skill classes' vftables, RTTI
// and inline functions are emitted here, as in the base build. SetSKTyepBase and the Init*Skill functions are generated
// from the base build's code: each names its skill, then makes it.
#include "AegisBuilds.h"
#include <stdio.h>
#include <string>
#include "ZGuildMgr.h"
#include "SkillTypeBaseInfo.h"
#include "SkillTypeInfoMgr.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfo2.h"
#include "SkillID.h"
#include "Skills/SK_NV_BASIC.h"
#include "Skills/SK_NV_FIRSTAID.h"
#include "Skills/SK_NV_TRICKDEAD.h"
#include "Skills/SK_SM_SWORD.h"
#include "Skills/SK_SM_TWOHAND.h"
#include "Skills/SK_SM_RECOVERY.h"
#include "Skills/SK_SM_BASH.h"
#include "Skills/SK_SM_PROVOKE.h"
#include "Skills/SK_SM_MAGNUM.h"
#include "Skills/SK_SM_ENDURE.h"
#include "Skills/SK_SM_MOVINGRECOVERY.h"
#include "Skills/SK_SM_FATALBLOW.h"
#include "Skills/SK_SM_AUTOBERSERK.h"
#include "Skills/SK_MG_SRECOVERY.h"
#include "Skills/SK_MG_SIGHT.h"
#include "Skills/SK_MG_NAPALMBEAT.h"
#include "Skills/SK_MG_SAFETYWALL.h"
#include "Skills/SK_MG_SOULSTRIKE.h"
#include "Skills/SK_MG_COLDBOLT.h"
#include "Skills/SK_MG_FROSTDIVER.h"
#include "Skills/SK_MG_STONECURSE.h"
#include "Skills/SK_MG_FIREBALL.h"
#include "Skills/SK_MG_FIREBOLT.h"
#include "Skills/SK_MG_FIREWALL.h"
#include "Skills/SK_MG_LIGHTNINGBOLT.h"
#include "Skills/SK_MG_THUNDERSTORM.h"
#include "Skills/SK_MG_ENERGYCOAT.h"
#include "Skills/SK_AL_DP.h"
#include "Skills/SK_AL_DEMONBANE.h"
#include "Skills/SK_AL_RUWACH.h"
#include "Skills/SK_AL_PNEUMA.h"
#include "Skills/SK_AL_TELEPORT.h"
#include "Skills/SK_AL_WARP.h"
#include "Skills/SK_AL_HEAL.h"
#include "Skills/SK_AL_INCAGI.h"
#include "Skills/SK_AL_DECAGI.h"
#include "Skills/SK_AL_HOLYWATER.h"
#include "Skills/SK_AL_CRUCIS.h"
#include "Skills/SK_AL_ANGELUS.h"
#include "Skills/SK_AL_BLESSING.h"
#include "Skills/SK_AL_CURE.h"
#include "Skills/SK_AL_HOLYLIGHT.h"
#include "Skills/SK_MC_INCCARRY.h"
#include "Skills/SK_MC_DISCOUNT.h"
#include "Skills/SK_MC_OVERCHARGE.h"
#include "Skills/SK_MC_PUSHCART.h"
#include "Skills/SK_MC_IDENTIFY.h"
#include "Skills/SK_MC_VENDING.h"
#include "Skills/SK_MC_MAMMONITE.h"
#include "Skills/SK_MC_CARTREVOLUTION.h"
#include "Skills/SK_MC_CHANGECART.h"
#include "Skills/SK_MC_LOUD.h"
#include "Skills/SK_AC_OWL.h"
#include "Skills/SK_AC_VULTURE.h"
#include "Skills/SK_AC_CONCENTRATION.h"
#include "Skills/SK_AC_DOUBLE.h"
#include "Skills/SK_AC_SHOWER.h"
#include "Skills/SK_AC_MAKINGARROW.h"
#include "Skills/SK_AC_CHARGEARROW.h"
#include "Skills/SK_TF_DOUBLE.h"
#include "Skills/SK_TF_MISS.h"
#include "Skills/SK_TF_STEAL.h"
#include "Skills/SK_TF_HIDING.h"
#include "Skills/SK_TF_POISON.h"
#include "Skills/SK_TF_DETOXIFY.h"
#include "Skills/SK_TF_SPRINKLESAND.h"
#include "Skills/SK_TF_BACKSLIDING.h"
#include "Skills/SK_TF_PICKSTONE.h"
#include "Skills/SK_TF_THROWSTONE.h"
#include "Skills/SK_ALL_RESURRECTION.h"
#include "Skills/SK_KN_SPEARMASTERY.h"
#include "Skills/SK_KN_PIERCE.h"
#include "Skills/SK_KN_BRANDISHSPEAR.h"
#include "Skills/SK_KN_SPEARSTAB.h"
#include "Skills/SK_KN_SPEARBOOMERANG.h"
#include "Skills/SK_KN_TWOHANDQUICKEN.h"
#include "Skills/SK_KN_AUTOCOUNTER.h"
#include "Skills/SK_KN_BOWLINGBASH.h"
#include "Skills/SK_KN_RIDING.h"
#include "Skills/SK_KN_CAVALIERMASTERY.h"
#include "Skills/SK_KN_CHARGEATK.h"
#include "Skills/SK_PR_MACEMASTERY.h"
#include "Skills/SK_PR_IMPOSITIO.h"
#include "Skills/SK_PR_SUFFRAGIUM.h"
#include "Skills/SK_PR_ASPERSIO.h"
#include "Skills/SK_PR_BENEDICTIO.h"
#include "Skills/SK_PR_SANCTUARY.h"
#include "Skills/SK_PR_STRECOVERY.h"
#include "Skills/SK_PR_SLOWPOISON.h"
#include "Skills/SK_PR_KYRIE.h"
#include "Skills/SK_PR_MAGNIFICAT.h"
#include "Skills/SK_PR_GLORIA.h"
#include "Skills/SK_PR_LEXDIVINA.h"
#include "Skills/SK_PR_TURNUNDEAD.h"
#include "Skills/SK_PR_LEXAETERNA.h"
#include "Skills/SK_PR_MAGNUS.h"
#include "Skills/SK_PR_REDEMPTIO.h"
#include "Skills/SK_WZ_FIREPILLAR.h"
#include "Skills/SK_WZ_SIGHTRASHER.h"
#include "Skills/SK_WZ_METEOR.h"
#include "Skills/SK_WZ_JUPITEL.h"
#include "Skills/SK_WZ_VERMILION.h"
#include "Skills/SK_WZ_WATERBALL.h"
#include "Skills/SK_WZ_ICEWALL.h"
#include "Skills/SK_WZ_FROSTNOVA.h"
#include "Skills/SK_WZ_STORMGUST.h"
#include "Skills/SK_WZ_EARTHSPIKE.h"
#include "Skills/SK_WZ_HEAVENDRIVE.h"
#include "Skills/SK_WZ_QUAGMIRE.h"
#include "Skills/SK_WZ_ESTIMATION.h"
#include "Skills/SK_WZ_SIGHTBLASTER.h"
#include "Skills/SK_BS_IRON.h"
#include "Skills/SK_BS_STEEL.h"
#include "Skills/SK_BS_ENCHANTEDSTONE.h"
#include "Skills/SK_BS_ORIDEOCON.h"
#include "Skills/SK_BS_DAGGER.h"
#include "Skills/SK_BS_SWORD.h"
#include "Skills/SK_BS_TWOHANDSWORD.h"
#include "Skills/SK_BS_AXE.h"
#include "Skills/SK_BS_MACE.h"
#include "Skills/SK_BS_KNUCKLE.h"
#include "Skills/SK_BS_SPEAR.h"
#include "Skills/SK_BS_HILTBINDING.h"
#include "Skills/SK_BS_FINDINGORE.h"
#include "Skills/SK_BS_WEAPONRESEARCH.h"
#include "Skills/SK_BS_REPAIRWEAPON.h"
#include "Skills/SK_BS_SKINTEMPER.h"
#include "Skills/SK_BS_HAMMERFALL.h"
#include "Skills/SK_BS_ADRENALINE.h"
#include "Skills/SK_BS_WEAPONPERFECT.h"
#include "Skills/SK_BS_OVERTHRUST.h"
#include "Skills/SK_BS_MAXIMIZE.h"
#include "Skills/SK_BS_GREED.h"
#include "Skills/SK_BS_UNFAIRLYTRICK.h"
#include "Skills/SK_HT_SKIDTRAP.h"
#include "Skills/SK_HT_LANDMINE.h"
#include "Skills/SK_HT_ANKLESNARE.h"
#include "Skills/SK_HT_SHOCKWAVE.h"
#include "Skills/SK_HT_SANDMAN.h"
#include "Skills/SK_HT_FLASHER.h"
#include "Skills/SK_HT_FREEZINGTRAP.h"
#include "Skills/SK_HT_BLASTMINE.h"
#include "Skills/SK_HT_CLAYMORETRAP.h"
#include "Skills/SK_HT_REMOVETRAP.h"
#include "Skills/SK_HT_TALKIEBOX.h"
#include "Skills/SK_HT_BEASTBANE.h"
#include "Skills/SK_HT_FALCON.h"
#include "Skills/SK_HT_STEELCROW.h"
#include "Skills/SK_HT_BLITZBEAT.h"
#include "Skills/SK_HT_DETECTING.h"
#include "Skills/SK_HT_SPRINGTRAP.h"
#include "Skills/SK_HT_PHANTASMIC.h"
#include "Skills/SK_AS_RIGHT.h"
#include "Skills/SK_AS_LEFT.h"
#include "Skills/SK_AS_KATAR.h"
#include "Skills/SK_AS_CLOAKING.h"
#include "Skills/SK_AS_SONICBLOW.h"
#include "Skills/SK_AS_GRIMTOOTH.h"
#include "Skills/SK_AS_ENCHANTPOISON.h"
#include "Skills/SK_AS_POISONREACT.h"
#include "Skills/SK_AS_VENOMDUST.h"
#include "Skills/SK_AS_SPLASHER.h"
#include "Skills/SK_AS_SONICACCEL.h"
#include "Skills/SK_AS_VENOMKNIFE.h"
#include "Skills/SK_NPC_PIERCINGATT.h"
#include "Skills/SK_NPC_MENTALBREAKER.h"
#include "Skills/SK_NPC_RANGEATTACK.h"
#include "Skills/SK_NPC_ATTRICHANGE.h"
#include "Skills/SK_NPC_CHANGEWATER.h"
#include "Skills/SK_NPC_CHANGEGROUND.h"
#include "Skills/SK_NPC_CHANGEFIRE.h"
#include "Skills/SK_NPC_CHANGEWIND.h"
#include "Skills/SK_NPC_CHANGEPOISON.h"
#include "Skills/SK_NPC_CHANGEHOLY.h"
#include "Skills/SK_NPC_CHANGEDARKNESS.h"
#include "Skills/SK_NPC_CHANGETELEKINESIS.h"
#include "Skills/SK_NPC_CHANGEUNDEAD2.h"
#include "Skills/SK_NPC_CRITICALSLASH.h"
#include "Skills/SK_NPC_COMBOATTACK.h"
#include "Skills/SK_NPC_GUIDEDATTACK.h"
#include "Skills/SK_NPC_SELFDESTRUCTION.h"
#include "Skills/SK_NPC_SPLASHATTACK.h"
#include "Skills/SK_NPC_SUICIDE.h"
#include "Skills/SK_NPC_POISON.h"
#include "Skills/SK_NPC_BLINDATTACK.h"
#include "Skills/SK_NPC_SILENCEATTACK.h"
#include "Skills/SK_NPC_STUNATTACK.h"
#include "Skills/SK_NPC_PETRIFYATTACK.h"
#include "Skills/SK_NPC_CURSEATTACK.h"
#include "Skills/SK_NPC_SLEEPATTACK.h"
#include "Skills/SK_NPC_RANDOMATTACK.h"
#include "Skills/SK_NPC_WATERATTACK.h"
#include "Skills/SK_NPC_GROUNDATTACK.h"
#include "Skills/SK_NPC_FIREATTACK.h"
#include "Skills/SK_NPC_WINDATTACK.h"
#include "Skills/SK_NPC_POISONATTACK.h"
#include "Skills/SK_NPC_HOLYATTACK.h"
#include "Skills/SK_NPC_DARKNESSATTACK.h"
#include "Skills/SK_NPC_TELEKINESISATTACK.h"
#include "Skills/SK_NPC_MAGICALATTACK.h"
#include "Skills/SK_NPC_METAMORPHOSIS.h"
#include "Skills/SK_NPC_PROVOCATION.h"
#include "Skills/SK_NPC_SMOKING.h"
#include "Skills/SK_NPC_SUMMONSLAVE.h"
#include "Skills/SK_NPC_EMOTION.h"
#include "Skills/SK_NPC_TRANSFORMATION.h"
#include "Skills/SK_NPC_BLOODDRAIN.h"
#include "Skills/SK_NPC_ENERGYDRAIN.h"
#include "Skills/SK_NPC_KEEPING.h"
#include "Skills/SK_NPC_DARKBREATH.h"
#include "Skills/SK_NPC_DARKBLESSING.h"
#include "Skills/SK_NPC_BARRIER.h"
#include "Skills/SK_NPC_DEFENDER.h"
#include "Skills/SK_NPC_LICK.h"
#include "Skills/SK_NPC_HALLUCINATION.h"
#include "Skills/SK_NPC_REBIRTH.h"
#include "Skills/SK_NPC_SUMMONMONSTER.h"
#include "Skills/SK_NPC_RANDOMMOVE.h"
#include "Skills/SK_NPC_SPEEDUP.h"
#include "Skills/SK_NPC_REVENGE.h"
#include "Skills/SK_NPC_WIDEHEALTHFEAR.h"
#include "Skills/SK_NPC_WIDEBODYBURNNING.h"
#include "Skills/SK_NPC_WIDEFROSTMISTY.h"
#include "Skills/SK_NPC_WIDECOLD.h"
#include "Skills/SK_NPC_WIDE_DEEP_SLEEP.h"
#include "Skills/SK_NPC_WIDESIREN.h"
#include "Skills/SK_RG_SNATCHER.h"
#include "Skills/SK_RG_STEALCOIN.h"
#include "Skills/SK_RG_BACKSTAP.h"
#include "Skills/SK_RG_TUNNELDRIVE.h"
#include "Skills/SK_RG_RAID.h"
#include "Skills/SK_RG_STRIPWEAPON.h"
#include "Skills/SK_RG_STRIPSHIELD.h"
#include "Skills/SK_RG_STRIPARMOR.h"
#include "Skills/SK_RG_STRIPHELM.h"
#include "Skills/SK_RG_INTIMIDATE.h"
#include "Skills/SK_RG_GRAFFITI.h"
#include "Skills/SK_RG_FLAGGRAFFITI.h"
#include "Skills/SK_RG_CLEANER.h"
#include "Skills/SK_RG_GANGSTER.h"
#include "Skills/SK_RG_COMPULSION.h"
#include "Skills/SK_RG_PLAGIARISM.h"
#include "Skills/SK_RG_CLOSECONFINE.h"
#include "Skills/SK_AM_AXEMASTERY.h"
#include "Skills/SK_AM_LEARNINGPOTION.h"
#include "Skills/SK_AM_PHARMACY.h"
#include "Skills/SK_AM_DEMONSTRATION.h"
#include "Skills/SK_AM_ACIDTERROR.h"
#include "Skills/SK_AM_POTIONPITCHER.h"
#include "Skills/SK_AM_CANNIBALIZE.h"
#include "Skills/SK_AM_SPHEREMINE.h"
#include "Skills/SK_AM_CP_WEAPON.h"
#include "Skills/SK_AM_CP_SHIELD.h"
#include "Skills/SK_AM_CP_ARMOR.h"
#include "Skills/SK_AM_CP_HELM.h"
#include "Skills/SK_AM_BIOETHICS.h"
#include "Skills/SK_AM_BIOTECHNOLOGY.h"
#include "Skills/SK_AM_CREATECREATURE.h"
#include "Skills/SK_AM_CULTIVATION.h"
#include "Skills/SK_AM_FLAMECONTROL.h"
#include "Skills/SK_AM_CALLHOMUN.h"
#include "Skills/SK_AM_REST.h"
#include "Skills/SK_AM_DRILLMASTER.h"
#include "Skills/SK_AM_HEALHOMUN.h"
#include "Skills/SK_AM_RESURRECTHOMUN.h"
#include "Skills/SK_BD_ADAPTATION.h"
#include "Skills/SK_BD_ENCORE.h"
#include "Skills/SK_BD_LULLABY.h"
#include "Skills/SK_BD_RICHMANKIM.h"
#include "Skills/SK_BD_ETERNALCHAOS.h"
#include "Skills/SK_BD_DRUMBATTLEFIELD.h"
#include "Skills/SK_BD_RINGNIBELUNGEN.h"
#include "Skills/SK_BD_ROKISWEIL.h"
#include "Skills/SK_BD_INTOABYSS.h"
#include "Skills/SK_BD_SIEGFRIED.h"
#include "Skills/SK_BA_MUSICALLESSON.h"
#include "Skills/SK_BA_MUSICALSTRIKE.h"
#include "Skills/SK_BA_DISSONANCE.h"
#include "Skills/SK_BA_FROSTJOKER.h"
#include "Skills/SK_BA_WHISTLE.h"
#include "Skills/SK_BA_ASSASSINCROSS.h"
#include "Skills/SK_BA_POEMBRAGI.h"
#include "Skills/SK_BA_APPLEIDUN.h"
#include "Skills/SK_BA_PANGVOICE.h"
#include "Skills/SK_DC_DANCINGLESSON.h"
#include "Skills/SK_DC_THROWARROW.h"
#include "Skills/SK_DC_UGLYDANCE.h"
#include "Skills/SK_DC_SCREAM.h"
#include "Skills/SK_DC_HUMMING.h"
#include "Skills/SK_DC_DONTFORGETME.h"
#include "Skills/SK_DC_FORTUNEKISS.h"
#include "Skills/SK_DC_SERVICEFORYOU.h"
#include "Skills/SK_DC_WINKCHARM.h"
#include "Skills/SK_CR_TRUST.h"
#include "Skills/SK_CR_AUTOGUARD.h"
#include "Skills/SK_CR_SHIELDCHARGE.h"
#include "Skills/SK_CR_SHIELDBOOMERANG.h"
#include "Skills/SK_CR_REFLECTSHIELD.h"
#include "Skills/SK_CR_HOLYCROSS.h"
#include "Skills/SK_CR_GRANDCROSS.h"
#include "Skills/SK_CR_DEVOTION.h"
#include "Skills/SK_CR_PROVIDENCE.h"
#include "Skills/SK_CR_DEFENDER.h"
#include "Skills/SK_CR_SPEARQUICKEN.h"
#include "Skills/SK_CR_SHRINK.h"
#include "Skills/SK_MO_IRONHAND.h"
#include "Skills/SK_MO_SPIRITSRECOVERY.h"
#include "Skills/SK_MO_CALLSPIRITS.h"
#include "Skills/SK_MO_ABSORBSPIRITS.h"
#include "Skills/SK_MO_TRIPLEATTACK.h"
#include "Skills/SK_MO_BODYRELOCATION.h"
#include "Skills/SK_MO_DODGE.h"
#include "Skills/SK_MO_INVESTIGATE.h"
#include "Skills/SK_MO_FINGEROFFENSIVE.h"
#include "Skills/SK_MO_STEELBODY.h"
#include "Skills/SK_MO_BLADESTOP.h"
#include "Skills/SK_MO_EXPLOSIONSPIRITS.h"
#include "Skills/SK_MO_EXTREMITYFIST.h"
#include "Skills/SK_MO_CHAINCOMBO.h"
#include "Skills/SK_MO_COMBOFINISH.h"
#include "Skills/SK_MO_KITRANSLATION.h"
#include "Skills/SK_MO_BALKYOUNG.h"
#include "Skills/SK_SA_ADVANCEDBOOK.h"
#include "Skills/SK_SA_CASTCANCEL.h"
#include "Skills/SK_SA_MAGICROD.h"
#include "Skills/SK_SA_SPELLBREAKER.h"
#include "Skills/SK_SA_FREECAST.h"
#include "Skills/SK_SA_AUTOSPELL.h"
#include "Skills/SK_SA_FLAMELAUNCHER.h"
#include "Skills/SK_SA_FROSTWEAPON.h"
#include "Skills/SK_SA_LIGHTNINGLOADER.h"
#include "Skills/SK_SA_SEISMICWEAPON.h"
#include "Skills/SK_SA_DRAGONOLOGY.h"
#include "Skills/SK_SA_VOLCANO.h"
#include "Skills/SK_SA_DELUGE.h"
#include "Skills/SK_SA_VIOLENTGALE.h"
#include "Skills/SK_SA_LANDPROTECTOR.h"
#include "Skills/SK_SA_DISPELL.h"
#include "Skills/SK_SA_ABRACADABRA.h"
#include "Skills/SK_SA_MONOCELL.h"
#include "Skills/SK_SA_CLASSCHANGE.h"
#include "Skills/SK_SA_SUMMONMONSTER.h"
#include "Skills/SK_SA_REVERSEORCISH.h"
#include "Skills/SK_SA_DEATH.h"
#include "Skills/SK_SA_FORTUNE.h"
#include "Skills/SK_SA_TAMINGMONSTER.h"
#include "Skills/SK_SA_QUESTION.h"
#include "Skills/SK_SA_GRAVITY.h"
#include "Skills/SK_SA_LEVELUP.h"
#include "Skills/SK_SA_INSTANTDEATH.h"
#include "Skills/SK_SA_FULLRECOVERY.h"
#include "Skills/SK_SA_COMA.h"
#include "Skills/SK_SA_CREATECON.h"
#include "Skills/SK_SA_ELEMENTWATER.h"
#include "Skills/SK_SA_ELEMENTGROUND.h"
#include "Skills/SK_SA_ELEMENTFIRE.h"
#include "Skills/SK_SA_ELEMENTWIND.h"
#include "Skills/SK_WE_MALE.h"
#include "Skills/SK_WE_FEMALE.h"
#include "Skills/SK_WE_CALLPARTNER.h"
#include "Skills/SK_ITM_TOMAHAWK.h"
#include "Skills/SK_NPC_DARKCROSS.h"
#include "Skills/SK_NPC_GRANDDARKNESS.h"
#include "Skills/SK_NPC_DARKSTRIKE.h"
#include "Skills/SK_NPC_DARKTHUNDER.h"
#include "Skills/SK_NPC_STOP.h"
#include "Skills/SK_NPC_WEAPONBRAKER.h"
#include "Skills/SK_NPC_ARMORBRAKE.h"
#include "Skills/SK_NPC_HELMBRAKE.h"
#include "Skills/SK_NPC_SHIELDBRAKE.h"
#include "Skills/SK_NPC_UNDEADATTACK.h"
#include "Skills/SK_NPC_CHANGEUNDEAD.h"
#include "Skills/SK_NPC_POWERUP.h"
#include "Skills/SK_NPC_AGIUP.h"
#include "Skills/SK_NPC_SIEGEMODE.h"
#include "Skills/SK_NPC_CALLSLAVE.h"
#include "Skills/SK_NPC_INVISIBLE.h"
#include "Skills/SK_NPC_RUN.h"
#include "Skills/SK_NPC_EMOTION_ON.h"
#include "Skills/SK_LK_AURABLADE.h"
#include "Skills/SK_LK_PARRYING.h"
#include "Skills/SK_LK_CONCENTRATION.h"
#include "Skills/SK_LK_TENSIONRELAX.h"
#include "Skills/SK_LK_BERSERK.h"
#include "Skills/SK_LK_FURY.h"
#include "Skills/SK_LK_SPIRALPIERCE.h"
#include "Skills/SK_LK_HEADCRUSH.h"
#include "Skills/SK_LK_JOINTBEAT.h"
#include "Skills/SK_HP_ASSUMPTIO.h"
#include "Skills/SK_HP_BASILICA.h"
#include "Skills/SK_HP_MEDITATIO.h"
#include "Skills/SK_HW_SOULDRAIN.h"
#include "Skills/SK_HW_MAGICCRASHER.h"
#include "Skills/SK_HW_MAGICPOWER.h"
#include "Skills/SK_HW_NAPALMVULCAN.h"
#include "Skills/SK_PA_PRESSURE.h"
#include "Skills/SK_PA_SACRIFICE.h"
#include "Skills/SK_PA_GOSPEL.h"
#include "Skills/SK_CH_PALMSTRIKE.h"
#include "Skills/SK_CH_TIGERFIST.h"
#include "Skills/SK_CH_CHAINCRUSH.h"
#include "Skills/SK_CH_SOULCOLLECT.h"
#include "Skills/SK_PF_HPCONVERSION.h"
#include "Skills/SK_PF_SOULCHANGE.h"
#include "Skills/SK_PF_SOULBURN.h"
#include "Skills/SK_PF_MINDBREAKER.h"
#include "Skills/SK_PF_MEMORIZE.h"
#include "Skills/SK_PF_FOGWALL.h"
#include "Skills/SK_PF_SPIDERWEB.h"
#include "Skills/SK_ASC_KATAR.h"
#include "Skills/SK_ASC_EDP.h"
#include "Skills/SK_ASC_BREAKER.h"
#include "Skills/SK_ASC_METEORASSAULT.h"
#include "Skills/SK_ASC_CDP.h"
#include "Skills/SK_SN_SIGHT.h"
#include "Skills/SK_SN_FALCONASSAULT.h"
#include "Skills/SK_SN_SHARPSHOOTING.h"
#include "Skills/SK_SN_WINDWALK.h"
#include "Skills/SK_WS_MELTDOWN.h"
#include "Skills/SK_WS_CREATECOIN.h"
#include "Skills/SK_WS_CREATENUGGET.h"
#include "Skills/SK_WS_CARTBOOST.h"
#include "Skills/SK_WS_SYSTEMCREATE.h"
#include "Skills/SK_ST_CHASEWALK.h"
#include "Skills/SK_ST_REJECTSWORD.h"
#include "Skills/SK_ST_STEALBACKPACK.h"
#include "Skills/SK_CG_ARROWVULCAN.h"
#include "Skills/SK_CG_MOONLIT.h"
#include "Skills/SK_CG_MARIONETTE.h"
#include "Skills/SK_ST_PRESERVE.h"
#include "Skills/SK_ST_FULLSTRIP.h"
#include "Skills/SK_WS_WEAPONREFINE.h"
#include "Skills/SK_CR_SLIMPITCHER.h"
#include "Skills/SK_CR_FULLPROTECTION.h"
#include "Skills/SK_WE_BABY.h"
#include "Skills/SK_WE_CALLPARENT.h"
#include "Skills/SK_WE_CALLBABY.h"
#include "Skills/SK_TK_RUN.h"
#include "Skills/SK_TK_READYSTORM.h"
#include "Skills/SK_TK_STORMKICK.h"
#include "Skills/SK_TK_READYDOWN.h"
#include "Skills/SK_TK_DOWNKICK.h"
#include "Skills/SK_TK_READYTURN.h"
#include "Skills/SK_TK_TURNKICK.h"
#include "Skills/SK_TK_READYCOUNTER.h"
#include "Skills/SK_TK_COUNTER.h"
#include "Skills/SK_TK_DODGE.h"
#include "Skills/SK_TK_JUMPKICK.h"
#include "Skills/SK_TK_HPTIME.h"
#include "Skills/SK_TK_SPTIME.h"
#include "Skills/SK_TK_POWER.h"
#include "Skills/SK_TK_SEVENWIND.h"
#include "Skills/SK_TK_MISSION.h"
#include "Skills/SK_TK_HIGHJUMP.h"
#include "Skills/SK_SG_FEEL.h"
#include "Skills/SK_SG_SUN_WARM.h"
#include "Skills/SK_SG_MOON_WARM.h"
#include "Skills/SK_SG_STAR_WARM.h"
#include "Skills/SK_SG_HATE.h"
#include "Skills/SK_SG_SUN_ANGER.h"
#include "Skills/SK_SG_MOON_ANGER.h"
#include "Skills/SK_SG_STAR_ANGER.h"
#include "Skills/SK_SG_SUN_COMFORT.h"
#include "Skills/SK_SG_MOON_COMFORT.h"
#include "Skills/SK_SG_STAR_COMFORT.h"
#include "Skills/SK_SG_SUN_BLESS.h"
#include "Skills/SK_SG_MOON_BLESS.h"
#include "Skills/SK_SG_STAR_BLESS.h"
#include "Skills/SK_SG_DEVIL.h"
#include "Skills/SK_SG_FRIEND.h"
#include "Skills/SK_SG_KNOWLEDGE.h"
#include "Skills/SK_SG_FUSION.h"
#include "Skills/SK_SL_ALCHEMIST.h"
#include "Skills/SK_AM_BERSERKPITCHER.h"
#include "Skills/SK_SL_MONK.h"
#include "Skills/SK_SL_STAR.h"
#include "Skills/SK_SL_SAGE.h"
#include "Skills/SK_SL_CRUSADER.h"
#include "Skills/SK_SL_SUPERNOVICE.h"
#include "Skills/SK_SL_KNIGHT.h"
#include "Skills/SK_SL_WIZARD.h"
#include "Skills/SK_SL_PRIEST.h"
#include "Skills/SK_SL_BARDDANCER.h"
#include "Skills/SK_SL_ROGUE.h"
#include "Skills/SK_SL_ASSASIN.h"
#include "Skills/SK_SL_BLACKSMITH.h"
#include "Skills/SK_BS_ADRENALINE2.h"
#include "Skills/SK_SL_HUNTER.h"
#include "Skills/SK_SL_SOULLINKER.h"
#include "Skills/SK_SL_DEATHKNIGHT.h"
#include "Skills/SK_SL_COLLECTOR.h"
#include "Skills/SK_SL_NINJA.h"
#include "Skills/SK_SL_GUNNER.h"
#include "Skills/SK_SL_KAIZEL.h"
#include "Skills/SK_SL_KAAHI.h"
#include "Skills/SK_SL_KAUPE.h"
#include "Skills/SK_SL_KAITE.h"
#include "Skills/SK_SL_KAINA.h"
#include "Skills/SK_SL_STIN.h"
#include "Skills/SK_SL_STUN.h"
#include "Skills/SK_SL_SMA.h"
#include "Skills/SK_SL_SWOO.h"
#include "Skills/SK_SL_SKE.h"
#include "Skills/SK_SL_SKA.h"
#include "Skills/SK_SL_HIGH.h"
#include "Skills/SK_KN_ONEHAND.h"
#include "Skills/SK_AM_TWILIGHT1.h"
#include "Skills/SK_AM_TWILIGHT2.h"
#include "Skills/SK_AM_TWILIGHT3.h"
#include "Skills/SK_HT_POWER.h"
#include "Skills/SK_SM_SELFPROVOKE.h"
#include "Skills/SK_PA_SHIELDCHAIN.h"
#include "Skills/SK_HP_MANARECHARGE.h"
#include "Skills/SK_PF_DOUBLECASTING.h"
#include "Skills/SK_HW_GANBANTEIN.h"
#include "Skills/SK_HW_GRAVITATION.h"
#include "Skills/SK_WS_CARTTERMINATION.h"
#include "Skills/SK_WS_OVERTHRUSTMAX.h"
#include "Skills/SK_CG_LONGINGFREEDOM.h"
#include "Skills/SK_CG_HERMODE.h"
#include "Skills/SK_CG_TAROTCARD.h"
#include "Skills/SK_CR_ACIDDEMONSTRATION.h"
#include "Skills/SK_CR_CULTIVATION.h"
#include "Skills/SK_ITEM_ENCHANTARMS.h"
#include "Skills/SK_GS_GLITTERING.h"
#include "Skills/SK_GS_FLING.h"
#include "Skills/SK_GS_TRIPLEACTION.h"
#include "Skills/SK_GS_BULLSEYE.h"
#include "Skills/SK_GS_MADNESSCANCEL.h"
#include "Skills/SK_GS_ADJUSTMENT.h"
#include "Skills/SK_GS_INCREASING.h"
#include "Skills/SK_GS_MAGICALBULLET.h"
#include "Skills/SK_GS_CRACKER.h"
#include "Skills/SK_GS_SINGLEACTION.h"
#include "Skills/SK_GS_SNAKEEYE.h"
#include "Skills/SK_GS_CHAINACTION.h"
#include "Skills/SK_GS_TRACKING.h"
#include "Skills/SK_GS_DISARM.h"
#include "Skills/SK_GS_PIERCINGSHOT.h"
#include "Skills/SK_GS_RAPIDSHOWER.h"
#include "Skills/SK_GS_DESPERADO.h"
#include "Skills/SK_GS_GATLINGFEVER.h"
#include "Skills/SK_GS_DUST.h"
#include "Skills/SK_GS_FULLBUSTER.h"
#include "Skills/SK_GS_SPREADATTACK.h"
#include "Skills/SK_GS_GROUNDDRIFT.h"
#include "Skills/SK_NJ_TOBIDOUGU.h"
#include "Skills/SK_NJ_SYURIKEN.h"
#include "Skills/SK_NJ_KUNAI.h"
#include "Skills/SK_NJ_HUUMA.h"
#include "Skills/SK_NJ_ZENYNAGE.h"
#include "Skills/SK_NJ_TATAMIGAESHI.h"
#include "Skills/SK_NJ_KASUMIKIRI.h"
#include "Skills/SK_NJ_SHADOWJUMP.h"
#include "Skills/SK_NJ_KIRIKAGE.h"
#include "Skills/SK_NJ_UTSUSEMI.h"
#include "Skills/SK_NJ_BUNSINJYUTSU.h"
#include "Skills/SK_NJ_NINPOU.h"
#include "Skills/SK_NJ_KOUENKA.h"
#include "Skills/SK_NJ_KAENSIN.h"
#include "Skills/SK_NJ_BAKUENRYU.h"
#include "Skills/SK_NJ_HYOUSENSOU.h"
#include "Skills/SK_NJ_SUITON.h"
#include "Skills/SK_NJ_HYOUSYOURAKU.h"
#include "Skills/SK_NJ_HUUJIN.h"
#include "Skills/SK_NJ_RAIGEKISAI.h"
#include "Skills/SK_NJ_KAMAITACHI.h"
#include "Skills/SK_NJ_NEN.h"
#include "Skills/SK_NJ_ISSEN.h"
#include "Skills/SK_MB_FIGHTING.h"
#include "Skills/SK_MB_NEUTRAL.h"
#include "Skills/SK_MB_TAIMING_PUTI.h"
#include "Skills/SK_MB_WHITEPOTION.h"
#include "Skills/SK_MB_MENTAL.h"
#include "Skills/SK_MB_CARDPITCHER.h"
#include "Skills/SK_MB_PETPITCHER.h"
#include "Skills/SK_MB_BODYSTUDY.h"
#include "Skills/SK_MB_BODYALTER.h"
#include "Skills/SK_MB_PETMEMORY.h"
#include "Skills/SK_MB_M_TELEPORT.h"
#include "Skills/SK_MB_B_GAIN.h"
#include "Skills/SK_MB_M_GAIN.h"
#include "Skills/SK_MB_MISSION.h"
#include "Skills/SK_MB_MUNAKKNOWLEDGE.h"
#include "Skills/SK_MB_MUNAKBALL.h"
#include "Skills/SK_MB_SCROLL.h"
#include "Skills/SK_MB_B_GATHERING.h"
#include "Skills/SK_MB_M_GATHERING.h"
#include "Skills/SK_MB_B_EXCLUDE.h"
#include "Skills/SK_MB_B_DRIFT.h"
#include "Skills/SK_MB_B_WALLRUSH.h"
#include "Skills/SK_MB_M_WALLRUSH.h"
#include "Skills/SK_MB_B_WALLSHIFT.h"
#include "Skills/SK_MB_M_WALLCRASH.h"
#include "Skills/SK_MB_M_REINCARNATION.h"
#include "Skills/SK_MB_B_EQUIP.h"
#include "Skills/SK_AM_TWILIGHT4.h"
#include "Skills/SK_DE_BERSERKAIZER.h"
#include "Skills/SK_DA_DARKPOWER.h"
#include "Skills/SK_DE_PASSIVE.h"
#include "Skills/SK_DE_PATTACK.h"
#include "Skills/SK_DE_PSPEED.h"
#include "Skills/SK_DE_PDEFENSE.h"
#include "Skills/SK_DE_PCRITICAL.h"
#include "Skills/SK_DE_PHP.h"
#include "Skills/SK_DE_PSP.h"
#include "Skills/SK_DE_RESET.h"
#include "Skills/SK_DE_RANKING.h"
#include "Skills/SK_DE_PTRIPLE.h"
#include "Skills/SK_DE_ENERGY.h"
#include "Skills/SK_DE_NIGHTMARE.h"
#include "Skills/SK_DE_SLASH.h"
#include "Skills/SK_DE_COIL.h"
#include "Skills/SK_DE_WAVE.h"
#include "Skills/SK_DE_REBIRTH.h"
#include "Skills/SK_DE_AURA.h"
#include "Skills/SK_DE_FREEZER.h"
#include "Skills/SK_DE_CHANGEATTACK.h"
#include "Skills/SK_DE_PUNISH.h"
#include "Skills/SK_DE_POISON.h"
#include "Skills/SK_DE_INSTANT.h"
#include "Skills/SK_DE_WARNING.h"
#include "Skills/SK_DE_RANKEDKNIFE.h"
#include "Skills/SK_DE_RANKEDGRADIUS.h"
#include "Skills/SK_DE_GAUGE.h"
#include "Skills/SK_DE_GTIME.h"
#include "Skills/SK_DE_GPAIN.h"
#include "Skills/SK_DE_GSKILL.h"
#include "Skills/SK_DE_GKILL.h"
#include "Skills/SK_DE_ACCEL.h"
#include "Skills/SK_DE_BLOCKDOUBLE.h"
#include "Skills/SK_DE_BLOCKMELEE.h"
#include "Skills/SK_DE_BLOCKFAR.h"
#include "Skills/SK_DE_FRONTATTACK.h"
#include "Skills/SK_DE_DANGERATTACK.h"
#include "Skills/SK_DE_TWINATTACK.h"
#include "Skills/SK_DE_WINDATTACK.h"
#include "Skills/SK_DE_WATERATTACK.h"
#include "Skills/SK_DA_ENERGY.h"
#include "Skills/SK_DA_CLOUD.h"
#include "Skills/SK_DA_FIRSTSLOT.h"
#include "Skills/SK_DA_HEADDEF.h"
#include "Skills/SK_DA_SPACE.h"
#include "Skills/SK_DA_TRANSFORM.h"
#include "Skills/SK_DA_EXPLOSION.h"
#include "Skills/SK_DA_REWARD.h"
#include "Skills/SK_DA_CRUSH.h"
#include "Skills/SK_DA_ITEMREBUILD.h"
#include "Skills/SK_DA_ILLUSION.h"
#include "Skills/SK_DA_NUETRALIZE.h"
#include "Skills/SK_DA_RUNNER.h"
#include "Skills/SK_DA_TRANSFER.h"
#include "Skills/SK_DA_WALL.h"
#include "Skills/SK_DA_REVENGE.h"
#include "Skills/SK_DA_EARPLUG.h"
#include "Skills/SK_DA_CONTRACT.h"
#include "Skills/SK_DA_BLACK.h"
#include "Skills/SK_DA_DREAM.h"
#include "Skills/SK_DA_MAGICCART.h"
#include "Skills/SK_DA_COPY.h"
#include "Skills/SK_DA_CRYSTAL.h"
#include "Skills/SK_DA_EXP.h"
#include "Skills/SK_DA_CARTSWING.h"
#include "Skills/SK_DA_REBUILD.h"
#include "Skills/SK_DA_JOBCHANGE.h"
#include "Skills/SK_DA_EDARKNESS.h"
#include "Skills/SK_DA_EGUARDIAN.h"
#include "Skills/SK_DA_TIMEOUT.h"
#include "Skills/SK_ALL_TIMEIN.h"
#include "Skills/SK_DA_ZENYRANK.h"
#include "Skills/SK_DA_ACCESSORYMIX.h"
#include "Skills/SK_NPC_TALK.h"
#include "Skills/SK_NPC_HELLPOWER.h"
#include "Skills/SK_NPC_WIDEHELLDIGNITY.h"
#include "Skills/SK_NPC_INVINCIBLE.h"
#include "Skills/SK_NPC_INVINCIBLEOFF.h"
#include "Skills/SK_NPC_ALLHEAL.h"
#include "Skills/SK_GM_SANDMAN.h"
#include "Skills/SK_CASH_BLESSING.h"
#include "Skills/SK_CASH_INCAGI.h"
#include "Skills/SK_CASH_ASSUMPTIO.h"
#include "Skills/SK_ALL_CATCRY.h"
#include "Skills/SK_ALL_PARTYFLEE.h"
#include "Skills/SK_ALL_ANGEL_PROTECT.h"
#include "Skills/SK_ALL_DREAM_SUMMERNIGHT.h"
#include "Skills/SK_ALL_REVERSEORCISH.h"
#include "Skills/SK_ALL_WEWISH.h"
#include "Skills/SK_ALL_SONKRAN.h"
#include "Skills/SK_ALL_BUYING_STORE.h"
#include "Skills/SK_NPC_EARTHQUAKE.h"
#include "Skills/SK_NPC_FIREBREATH.h"
#include "Skills/SK_NPC_ICEBREATH.h"
#include "Skills/SK_NPC_THUNDERBREATH.h"
#include "Skills/SK_NPC_ACIDBREATH.h"
#include "Skills/SK_NPC_DARKNESSBREATH.h"
#include "Skills/SK_NPC_DRAGONFEAR.h"
#include "Skills/SK_NPC_BLEEDING.h"
#include "Skills/SK_NPC_PULSESTRIKE.h"
#include "Skills/SK_NPC_HELLJUDGEMENT.h"
#include "Skills/SK_NPC_WIDESILENCE.h"
#include "Skills/SK_NPC_WIDEFREEZE.h"
#include "Skills/SK_NPC_WIDEBLEEDING.h"
#include "Skills/SK_NPC_WIDESTONE.h"
#include "Skills/SK_NPC_WIDECONFUSE.h"
#include "Skills/SK_NPC_WIDESLEEP.h"
#include "Skills/SK_NPC_WIDESIGHT.h"
#include "Skills/SK_NPC_WIDESTUN.h"
#include "Skills/SK_NPC_WIDECURSE.h"
#include "Skills/SK_NPC_EVILLAND.h"
#include "Skills/SK_NPC_MAGICMIRROR.h"
#include "Skills/SK_NPC_SLOWCAST.h"
#include "Skills/SK_NPC_CRITICALWOUND.h"
#include "Skills/SK_NPC_EXPULSION.h"
#include "Skills/SK_NPC_STONESKIN.h"
#include "Skills/SK_NPC_ANTIMAGIC.h"
#include "Skills/SK_MER_CRASH.h"
#include "Skills/SK_MER_REGAIN.h"
#include "Skills/SK_MER_TENDER.h"
#include "Skills/SK_MER_BENEDICTION.h"
#include "Skills/SK_MER_RECUPERATE.h"
#include "Skills/SK_MER_MENTALCURE.h"
#include "Skills/SK_MER_COMPRESS.h"
#include "Skills/SK_MER_SCAPEGOAT.h"
#include "Skills/SK_NPC_VAMPIRE_GIFT.h"
#include "Skills/SK_NPC_WIDESOULDRAIN.h"
#include "Skills/SK_ALL_INCCARRY.h"
#include "Skills/SK_ALL_ODINS_RECALL.h"
#include "Skills/SK_RETURN_TO_ELDICASTES.h"
#include "Skills/SK_ALL_GUARDIAN_RECALL.h"
#include "Skills/SK_ECLAGE_RECALL.h"
#include "Skills/SK_ALL_NIFLHEIM_RECALL.h"
#include "Skills/SkillTypeInfoAsb6.h"
#include "Skills/SkillTypeInfoAsb7.h"
#include "Skills/SK_ALL_ODINS_POWER.h"
#include "Skills/SK_RK_ENCHANTBLADE.h"
#include "Skills/SK_RK_SONICWAVE.h"
#include "Skills/SK_RK_DEATHBOUND.h"
#include "Skills/SK_RK_HUNDREDSPEAR.h"
#include "Skills/SK_RK_WINDCUTTER.h"
#include "Skills/SK_RK_IGNITIONBREAK.h"
#include "Skills/SK_RK_DRAGONTRAINING.h"
#include "Skills/SK_RK_DRAGONBREATH.h"
#include "Skills/SK_RK_DRAGONHOWLING.h"
#include "Skills/SK_RK_RUNEMASTERY.h"
#include "Skills/SK_RK_MILLENNIUMSHIELD.h"
#include "Skills/SK_RK_CRUSHSTRIKE.h"
#include "Skills/SK_RK_REFRESH.h"
#include "Skills/SK_RK_GIANTGROWTH.h"
#include "Skills/SK_RK_STONEHARDSKIN.h"
#include "Skills/SK_RK_VITALITYACTIVATION.h"
#include "Skills/SK_RK_STORMBLAST.h"
#include "Skills/SK_RK_FIGHTINGSPIRIT.h"
#include "Skills/SK_RK_ABUNDANCE.h"
#include "Skills/SK_RK_PHANTOMTHRUST.h"
#include "Skills/SK_GC_VENOMIMPRESS.h"
#include "Skills/SK_GC_CROSSIMPACT.h"
#include "Skills/SK_GC_DARKILLUSION.h"
#include "Skills/SK_GC_RESEARCHNEWPOISON.h"
#include "Skills/SK_GC_CREATENEWPOISON.h"
#include "Skills/SK_GC_ANTIDOTE.h"
#include "Skills/SK_GC_POISONINGWEAPON.h"
#include "Skills/SK_GC_WEAPONBLOCKING.h"
#include "Skills/SK_GC_COUNTERSLASH.h"
#include "Skills/SK_GC_WEAPONCRUSH.h"
#include "Skills/SK_GC_VENOMPRESSURE.h"
#include "Skills/SK_GC_POISONSMOKE.h"
#include "Skills/SK_GC_CLOAKINGEXCEED.h"
#include "Skills/SK_GC_PHANTOMMENACE.h"
#include "Skills/SK_GC_HALLUCINATIONWALK.h"
#include "Skills/SK_GC_ROLLINGCUTTER.h"
#include "Skills/SK_GC_CROSSRIPPERSLASHER.h"
#include "Skills/SK_AB_JUDEX.h"
#include "Skills/SK_AB_ANCILLA.h"
#include "Skills/SK_AB_ADORAMUS.h"
#include "Skills/SK_AB_CLEMENTIA.h"
#include "Skills/SK_AB_CANTO.h"
#include "Skills/SK_AB_CHEAL.h"
#include "Skills/SK_AB_EPICLESIS.h"
#include "Skills/SK_AB_PRAEFATIO.h"
#include "Skills/SK_AB_ORATIO.h"
#include "Skills/SK_AB_LAUDAAGNUS.h"
#include "Skills/SK_AB_LAUDARAMUS.h"
#include "Skills/SK_AB_EUCHARISTICA.h"
#include "Skills/SK_AB_RENOVATIO.h"
#include "Skills/SK_AB_HIGHNESSHEAL.h"
#include "Skills/SK_AB_CLEARANCE.h"
#include "Skills/SK_AB_EXPIATIO.h"
#include "Skills/SK_AB_DUPLELIGHT.h"
#include "Skills/SK_AB_DUPLELIGHT_MELEE.h"
#include "Skills/SK_AB_DUPLELIGHT_MAGIC.h"
#include "Skills/SK_AB_SILENTIUM.h"
#include "Skills/SK_AB_SECRAMENT.h"
#include "Skills/SK_WL_WHITEIMPRISON.h"
#include "Skills/SK_WL_SOULEXPANSION.h"
#include "Skills/SK_WL_FROSTMISTY.h"
#include "Skills/SK_WL_JACKFROST.h"
#include "Skills/SK_WL_MARSHOFABYSS.h"
#include "Skills/SK_WL_RECOGNIZEDSPELL.h"
#include "Skills/SK_WL_SIENNAEXECRATE.h"
#include "Skills/SK_WL_RADIUS.h"
#include "Skills/SK_WL_STASIS.h"
#include "Skills/SK_WL_DRAINLIFE.h"
#include "Skills/SK_WL_CRIMSONROCK.h"
#include "Skills/SK_WL_HELLINFERNO.h"
#include "Skills/SK_WL_COMET.h"
#include "Skills/SK_WL_CHAINLIGHTNING.h"
#include "Skills/SK_WL_CHAINLIGHTNING_ATK.h"
#include "Skills/SK_WL_EARTHSTRAIN.h"
#include "Skills/SK_WL_TETRAVORTEX.h"
#include "Skills/SK_WL_SUMMONFB.h"
#include "Skills/SK_WL_SUMMON_ATK_FIRE.h"
#include "Skills/SK_WL_SUMMONBL.h"
#include "Skills/SK_WL_SUMMON_ATK_WIND.h"
#include "Skills/SK_WL_SUMMONWB.h"
#include "Skills/SK_WL_SUMMON_ATK_WATER.h"
#include "Skills/SK_WL_SUMMONSTONE.h"
#include "Skills/SK_WL_SUMMON_ATK_GROUND.h"
#include "Skills/SK_WL_RELEASE.h"
#include "Skills/SK_WL_READING_SB.h"
#include "Skills/SK_WL_FREEZE_SP.h"
#include "Skills/SK_RA_ARROWSTORM.h"
#include "Skills/SK_RA_FEARBREEZE.h"
#include "Skills/SK_RA_RANGERMAIN.h"
#include "Skills/SK_RA_AIMEDBOLT.h"
#include "Skills/SK_RA_DETONATOR.h"
#include "Skills/SK_RA_ELECTRICSHOCKER.h"
#include "Skills/SK_RA_CLUSTERBOMB.h"
#include "Skills/SK_RA_WUGMASTERY.h"
#include "Skills/SK_RA_WUGRIDER.h"
#include "Skills/SK_RA_WUGDASH.h"
#include "Skills/SK_RA_WUGSTRIKE.h"
#include "Skills/SK_RA_WUGBITE.h"
#include "Skills/SK_RA_TOOTHOFWUG.h"
#include "Skills/SK_RA_SENSITIVEKEEN.h"
#include "Skills/SK_RA_CAMOUFLAGE.h"
#include "Skills/SK_RA_RESEARCHTRAP.h"
#include "Skills/SK_RA_MAGENTATRAP.h"
#include "Skills/SK_RA_COBALTTRAP.h"
#include "Skills/SK_RA_MAIZETRAP.h"
#include "Skills/SK_RA_VERDURETRAP.h"
#include "Skills/SK_RA_FIRINGTRAP.h"
#include "Skills/SK_RA_ICEBOUNDTRAP.h"
#include "Skills/SK_NC_MADOLICENCE.h"
#include "Skills/SK_NC_BOOSTKNUCKLE.h"
#include "Skills/SK_NC_PILEBUNKER.h"
#include "Skills/SK_NC_VULCANARM.h"
#include "Skills/SK_NC_FLAMELAUNCHER.h"
#include "Skills/SK_NC_COLDSLOWER.h"
#include "Skills/SK_NC_ARMSCANNON.h"
#include "Skills/SK_NC_ACCELERATION.h"
#include "Skills/SK_NC_HOVERING.h"
#include "Skills/SK_NC_F_SIDESLIDE.h"
#include "Skills/SK_NC_B_SIDESLIDE.h"
#include "Skills/SK_NC_MAINFRAME.h"
#include "Skills/SK_NC_SELFDESTRUCTION.h"
#include "Skills/SK_NC_SHAPESHIFT.h"
#include "Skills/SK_NC_EMERGENCYCOOL.h"
#include "Skills/SK_NC_INFRAREDSCAN.h"
#include "Skills/SK_NC_ANALYZE.h"
#include "Skills/SK_NC_MAGNETICFIELD.h"
#include "Skills/SK_NC_NEUTRALBARRIER.h"
#include "Skills/SK_NC_STEALTHFIELD.h"
#include "Skills/SK_NC_REPAIR.h"
#include "Skills/SK_NC_TRAININGAXE.h"
#include "Skills/SK_NC_RESEARCHFE.h"
#include "Skills/SK_NC_AXEBOOMERANG.h"
#include "Skills/SK_NC_POWERSWING.h"
#include "Skills/SK_NC_AXETORNADO.h"
#include "Skills/SK_NC_SILVERSNIPER.h"
#include "Skills/SK_NC_MAGICDECOY.h"
#include "Skills/SK_NC_DISJOINT.h"
#include "Skills/SK_LG_CANNONSPEAR.h"
#include "Skills/SK_LG_BANISHINGPOINT.h"
#include "Skills/SK_LG_TRAMPLE.h"
#include "Skills/SK_LG_SHIELDPRESS.h"
#include "Skills/SK_LG_REFLECTDAMAGE.h"
#include "Skills/SK_LG_PINPOINTATTACK.h"
#include "Skills/SK_LG_FORCEOFVANGUARD.h"
#include "Skills/SK_LG_RAGEBURST.h"
#include "Skills/SK_LG_SHIELDSPELL.h"
#include "Skills/SK_LG_EXEEDBREAK.h"
#include "Skills/SK_LG_OVERBRAND.h"
#include "Skills/SK_LG_OVERBRAND_BRANDISH.h"
#include "Skills/SK_LG_OVERBRAND_PLUSATK.h"
#include "Skills/SK_LG_PRESTIGE.h"
#include "Skills/SK_LG_BANDING.h"
#include "Skills/SK_LG_MOONSLASHER.h"
#include "Skills/SK_LG_RAYOFGENESIS.h"
#include "Skills/SK_LG_PIETY.h"
#include "Skills/SK_LG_EARTHDRIVE.h"
#include "Skills/SK_LG_HESPERUSLIT.h"
#include "Skills/SK_LG_INSPIRATION.h"
#include "Skills/SK_SR_DRAGONCOMBO.h"
#include "Skills/SK_SR_SKYNETBLOW.h"
#include "Skills/SK_SR_EARTHSHAKER.h"
#include "Skills/SK_SR_RAMPAGEBLASTER.h"
#include "Skills/SK_SR_KNUCKLEARROW.h"
#include "Skills/SK_SR_FALLENEMPIRE.h"
#include "Skills/SK_SR_TIGERCANNON.h"
#include "Skills/SK_SR_GATEOFHELL.h"
#include "Skills/SK_SR_CRESCENTELBOW.h"
#include "Skills/SK_SR_CRESCENTELBOW_AUTOSPELL.h"
#include "Skills/SK_SR_WINDMILL.h"
#include "Skills/SK_SR_CURSEDCIRCLE.h"
#include "Skills/SK_SR_LIGHTNINGWALK.h"
#include "Skills/SK_SR_RAISINGDRAGON.h"
#include "Skills/SK_SR_HOWLINGOFLION.h"
#include "Skills/SK_SR_RIDEINLIGHTNING.h"
#include "Skills/SK_SR_GENTLETOUCH_QUIET.h"
#include "Skills/SK_SR_GENTLETOUCH_CURE.h"
#include "Skills/SK_SR_GENTLETOUCH_ENERGYGAIN.h"
#include "Skills/SK_SR_GENTLETOUCH_CHANGE.h"
#include "Skills/SK_SR_GENTLETOUCH_REVITALIZE.h"
#include "Skills/SK_SR_ASSIMILATEPOWER.h"
#include "Skills/SK_SR_POWERVELOCITY.h"
#include "Skills/SK_SO_FIREWALK.h"
#include "Skills/SK_SO_ELECTRICWALK.h"
#include "Skills/SK_SO_SPELLFIST.h"
#include "Skills/SK_SO_PSYCHIC_WAVE.h"
#include "Skills/SK_SO_CLOUD_KILL.h"
#include "Skills/SK_SO_POISON_BUSTER.h"
#include "Skills/SK_SO_STRIKING.h"
#include "Skills/SK_SO_EARTHGRAVE.h"
#include "Skills/SK_SO_DIAMONDDUST.h"
#include "Skills/SK_SO_WARMER.h"
#include "Skills/SK_SO_VACUUM_EXTREME.h"
#include "Skills/SK_SO_VARETYR_SPEAR.h"
#include "Skills/SK_SO_ARRULLO.h"
#include "Skills/SK_SO_EL_CONTROL.h"
#include "Skills/SK_SO_SUMMON_AGNI.h"
#include "Skills/SK_SO_SUMMON_AQUA.h"
#include "Skills/SK_SO_SUMMON_VENTUS.h"
#include "Skills/SK_SO_SUMMON_TERA.h"
#include "Skills/SK_SO_EL_ACTION.h"
#include "Skills/SK_SO_EL_ANALYSIS.h"
#include "Skills/SK_SO_EL_SYMPATHY.h"
#include "Skills/SK_SO_EL_CURE.h"
#include "Skills/SK_SO_FIRE_INSIGNIA.h"
#include "Skills/SK_SO_WATER_INSIGNIA.h"
#include "Skills/SK_SO_WIND_INSIGNIA.h"
#include "Skills/SK_SO_EARTH_INSIGNIA.h"
#include "Skills/SK_SYS_FIRSTJOBLV.h"
#include "Skills/SK_SYS_SECONDJOBLV.h"
#include "Skills/SK_SC_FATALMENACE.h"
#include "Skills/SK_SC_REPRODUCE.h"
#include "Skills/SK_SC_AUTOSHADOWSPELL.h"
#include "Skills/SK_SC_SHADOWFORM.h"
#include "Skills/SK_SC_TRIANGLESHOT.h"
#include "Skills/SK_SC_BODYPAINT.h"
#include "Skills/SK_SC_INVISIBILITY.h"
#include "Skills/SK_SC_DEADLYINFECT.h"
#include "Skills/SK_SC_ENERVATION.h"
#include "Skills/SK_SC_GROOMY.h"
#include "Skills/SK_SC_IGNORANCE.h"
#include "Skills/SK_SC_LAZINESS.h"
#include "Skills/SK_SC_UNLUCKY.h"
#include "Skills/SK_SC_WEAKNESS.h"
#include "Skills/SK_SC_STRIPACCESSARY.h"
#include "Skills/SK_SC_MANHOLE.h"
#include "Skills/SK_SC_DIMENSIONDOOR.h"
#include "Skills/SK_SC_CHAOSPANIC.h"
#include "Skills/SK_SC_MAELSTROM.h"
#include "Skills/SK_SC_BLOODYLUST.h"
#include "Skills/SK_SC_FEINTBOMB.h"
#include "Skills/SK_WA_SWING_DANCE.h"
#include "Skills/SK_WA_SYMPHONY_OF_LOVER.h"
#include "Skills/SK_WA_MOONLIT_SERENADE.h"
#include "Skills/SK_MI_RUSH_WINDMILL.h"
#include "Skills/SK_MI_ECHOSONG.h"
#include "Skills/SK_MI_HARMONIZE.h"
#include "Skills/SK_WM_LESSON.h"
#include "Skills/SK_WM_METALICSOUND.h"
#include "Skills/SK_WM_REVERBERATION.h"
#include "Skills/SK_WM_REVERBERATION_MELEE.h"
#include "Skills/SK_WM_REVERBERATION_MAGIC.h"
#include "Skills/SK_WM_DOMINION_IMPULSE.h"
#include "Skills/SK_WM_SEVERE_RAINSTORM.h"
#include "Skills/SK_WM_SEVERE_RAINSTORM_MELEE.h"
#include "Skills/SK_WM_POEMOFNETHERWORLD.h"
#include "Skills/SK_WM_VOICEOFSIREN.h"
#include "Skills/SK_WM_DEADHILLHERE.h"
#include "Skills/SK_WM_LULLABY_DEEPSLEEP.h"
#include "Skills/SK_WM_SIRCLEOFNATURE.h"
#include "Skills/SK_WM_RANDOMIZESPELL.h"
#include "Skills/SK_WM_GLOOMYDAY.h"
#include "Skills/SK_WM_GREAT_ECHO.h"
#include "Skills/SK_WM_SONG_OF_MANA.h"
#include "Skills/SK_WM_DANCE_WITH_WUG.h"
#include "Skills/SK_WM_SOUND_OF_DESTRUCTION.h"
#include "Skills/SK_WM_SATURDAY_NIGHT_FEVER.h"
#include "Skills/SK_WM_LERADS_DEW.h"
#include "Skills/SK_WM_MELODYOFSINK.h"
#include "Skills/SK_WM_BEYOND_OF_WARCRY.h"
#include "Skills/SK_WM_UNLIMITED_HUMMING_VOICE.h"
#include "Skills/SK_GN_TRAINING_SWORD.h"
#include "Skills/SK_GN_REMODELING_CART.h"
#include "Skills/SK_GN_CART_TORNADO.h"
#include "Skills/SK_GN_CARTCANNON.h"
#include "Skills/SK_GN_CARTBOOST.h"
#include "Skills/SK_GN_THORNS_TRAP.h"
#include "Skills/SK_GN_BLOOD_SUCKER.h"
#include "Skills/SK_GN_SPORE_EXPLOSION.h"
#include "Skills/SK_GN_WALLOFTHORN.h"
#include "Skills/SK_GN_CRAZYWEED.h"
#include "Skills/SK_GN_CRAZYWEED_ATK.h"
#include "Skills/SK_GN_DEMONIC_FIRE.h"
#include "Skills/SK_GN_FIRE_EXPANSION.h"
#include "Skills/SK_GN_FIRE_EXPANSION_SMOKE_POWDER.h"
#include "Skills/SK_GN_FIRE_EXPANSION_TEAR_GAS.h"
#include "Skills/SK_GN_FIRE_EXPANSION_ACID.h"
#include "Skills/SK_GN_HELLS_PLANT.h"
#include "Skills/SK_GN_HELLS_PLANT_ATK.h"
#include "Skills/SK_GN_MANDRAGORA.h"
#include "Skills/SK_GN_SLINGITEM.h"
#include "Skills/SK_GN_SLINGITEM_RANGEMELEEATK.h"
#include "Skills/SK_GN_CHANGEMATERIAL.h"
#include "Skills/SK_GN_MIX_COOKING.h"
#include "Skills/SK_GN_MAKEBOMB.h"
#include "Skills/SK_GN_S_PHARMACY.h"
#include "Skills/SK_NPC_ASSASSINCROSS.h"
#include "Skills/SK_NPC_DISSONANCE.h"
#include "Skills/SK_NPC_UGLYDANCE.h"
#include "Skills/SK_KO_YAMIKUMO.h"
#include "Skills/SK_KO_RIGHT.h"
#include "Skills/SK_KO_LEFT.h"
#include "Skills/SK_KO_JYUMONJIKIRI.h"
#include "Skills/SK_KO_SETSUDAN.h"
#include "Skills/SK_KO_BAKURETSU.h"
#include "Skills/SK_KO_HAPPOKUNAI.h"
#include "Skills/SK_KO_MUCHANAGE.h"
#include "Skills/SK_KO_HUUMARANKA.h"
#include "Skills/SK_KO_MAKIBISHI.h"
#include "Skills/SK_KO_MEIKYOUSISUI.h"
#include "Skills/SK_KO_ZANZOU.h"
#include "Skills/SK_KO_JYUSATSU.h"
#include "Skills/SK_KO_KAHU_ENTEN.h"
#include "Skills/SK_KO_HYOUHU_HUBUKI.h"
#include "Skills/SK_KO_KAZEHU_SEIRAN.h"
#include "Skills/SK_KO_DOHU_KOUKAI.h"
#include "Skills/SK_KO_KAIHOU.h"
#include "Skills/SK_KO_ZENKAI.h"
#include "Skills/SK_KO_KYOUGAKU.h"
#include "Skills/SK_KO_GENWAKU.h"
#include "Skills/SK_KO_IZAYOI.h"
#include "Skills/SK_KG_KAGEHUMI.h"
#include "Skills/SK_KG_KYOMU.h"
#include "Skills/SK_KG_KAGEMUSYA.h"
#include "Skills/SK_OB_ZANGETSU.h"
#include "Skills/SK_OB_OBOROGENSOU.h"
#include "Skills/SK_OB_OBOROGENSOU_TRANSITION_ATK.h"
#include "Skills/SK_OB_AKAITSUKI.h"
#include "Skills/SK_MC_CARTDECORATE.h"
#include "Skills/SK_GD_APPROVAL.h"
#include "Skills/SK_GD_KAFRACONTRACT.h"
#include "Skills/SK_GD_GUARDRESEARCH.h"
#include "Skills/SK_GD_GUARDUP.h"
#include "Skills/SK_GD_EXTENSION.h"
#include "Skills/SK_GD_LEADERSHIP.h"
#include "Skills/SK_GD_GLORYWOUNDS.h"
#include "Skills/SK_GD_SOULCOLD.h"
#include "Skills/SK_GD_HAWKEYES.h"
#include "Skills/SK_GD_BATTLEORDER.h"
#include "Skills/SK_GD_REGENERATION.h"
#include "Skills/SK_GD_RESTORE.h"
#include "Skills/SK_GD_EMERGENCYCALL.h"
#include "Skills/SK_GD_DEVELOPMENT.h"
#include "Skills/SK_GD_ITEMEMERGENCYCALL.h"
#include "Skills/SK_GD_GUILD_STORAGE.h"
#include "Skills/SK_GD_EMERGENCY_MOVE.h"
#include "Skills/SK_GD_CHARGESHOUT_FLAG.h"
#include "Skills/SK_GD_CHARGESHOUT_BEATING.h"
#include "Skills/SK_HLIF_HEAL.h"
#include "Skills/SK_HLIF_AVOID.h"
#include "Skills/SK_HLIF_BRAIN.h"
#include "Skills/SK_HLIF_CHANGE.h"
#include "Skills/SK_HAMI_CASTLE.h"
#include "Skills/SK_HAMI_DEFENCE.h"
#include "Skills/SK_HAMI_SKIN.h"
#include "Skills/SK_HAMI_BLOODLUST.h"
#include "Skills/SK_HFLI_MOON.h"
#include "Skills/SK_HFLI_FLEET.h"
#include "Skills/SK_HFLI_SPEED.h"
#include "Skills/SK_HFLI_SBR44.h"
#include "Skills/SK_HVAN_CAPRICE.h"
#include "Skills/SK_HVAN_CHAOTIC.h"
#include "Skills/SK_HVAN_INSTRUCT.h"
#include "Skills/SK_HVAN_EXPLOSION.h"
#include "Skills/SK_MUTATION_BASEJOB.h"
#include "Skills/SK_MH_SUMMON_LEGION.h"
#include "Skills/SK_MH_NEEDLE_OF_PARALYZE.h"
#include "Skills/SK_MH_POISON_MIST.h"
#include "Skills/SK_MH_PAIN_KILLER.h"
#include "Skills/SK_MH_LIGHT_OF_REGENE.h"
#include "Skills/SK_MH_OVERED_BOOST.h"
#include "Skills/SK_MH_ERASER_CUTTER.h"
#include "Skills/SK_MH_XENO_SLASHER.h"
#include "Skills/SK_MH_SILENT_BREEZE.h"
#include "Skills/SK_MH_STYLE_CHANGE.h"
#include "Skills/SK_MH_SONIC_CLAW.h"
#include "Skills/SK_MH_SILVERVEIN_RUSH.h"
#include "Skills/SK_MH_MIDNIGHT_FRENZY.h"
#include "Skills/SK_MH_STAHL_HORN.h"
#include "Skills/SK_MH_GOLDENE_FERSE.h"
#include "Skills/SK_MH_STEINWAND.h"
#include "Skills/SK_MH_HEILIGE_STANGE.h"
#include "Skills/SK_MH_ANGRIFFS_MODUS.h"
#include "Skills/SK_MH_TINDER_BREAKER.h"
#include "Skills/SK_MH_CBC.h"
#include "Skills/SK_MH_EQC.h"
#include "Skills/SK_MH_MAGMA_FLOW.h"
#include "Skills/SK_MH_GRANITIC_ARMOR.h"
#include "Skills/SK_MH_LAVA_SLIDE.h"
#include "Skills/SK_MH_PYROCLASTIC.h"
#include "Skills/SK_MH_VOLCANIC_ASH.h"
#include "Skills/SK_EL_CIRCLE_OF_FIRE.h"
#include "Skills/SK_EL_FIRE_CLOAK.h"
#include "Skills/SK_EL_FIRE_MANTLE.h"
#include "Skills/SK_EL_WATER_SCREEN.h"
#include "Skills/SK_EL_WATER_DROP.h"
#include "Skills/SK_EL_WATER_BARRIER.h"
#include "Skills/SK_EL_WIND_STEP.h"
#include "Skills/SK_EL_WIND_CURTAIN.h"
#include "Skills/SK_EL_ZEPHYR.h"
#include "Skills/SK_EL_SOLID_SKIN.h"
#include "Skills/SK_EL_STONE_SHIELD.h"
#include "Skills/SK_EL_POWER_OF_GAIA.h"
#include "Skills/SK_EL_PYROTECHNIC.h"
#include "Skills/SK_EL_HEATER.h"
#include "Skills/SK_EL_TROPIC.h"
#include "Skills/SK_EL_AQUAPLAY.h"
#include "Skills/SK_EL_COOLER.h"
#include "Skills/SK_EL_CHILLY_AIR.h"
#include "Skills/SK_EL_GUST.h"
#include "Skills/SK_EL_BLAST.h"
#include "Skills/SK_EL_WILD_STORM.h"
#include "Skills/SK_EL_PETROLOGY.h"
#include "Skills/SK_EL_CURSED_SOIL.h"
#include "Skills/SK_EL_UPHEAVAL.h"
#include "Skills/SK_EL_FIRE_ARROW.h"
#include "Skills/SK_EL_FIRE_BOMB.h"
#include "Skills/SK_EL_FIRE_BOMB_ATK.h"
#include "Skills/SK_EL_FIRE_WAVE.h"
#include "Skills/SK_EL_FIRE_WAVE_ATK.h"
#include "Skills/SK_EL_ICE_NEEDLE.h"
#include "Skills/SK_EL_WATER_SCREW.h"
#include "Skills/SK_EL_WATER_SCREW_ATK.h"
#include "Skills/SK_EL_TIDAL_WEAPON.h"
#include "Skills/SK_EL_WIND_SLASH.h"
#include "Skills/SK_EL_HURRICANE.h"
#include "Skills/SK_EL_HURRICANE_ATK.h"
#include "Skills/SK_EL_TYPOON_MIS.h"
#include "Skills/SK_EL_TYPOON_MIS_ATK.h"
#include "Skills/SK_EL_STONE_HAMMER.h"
#include "Skills/SK_EL_ROCK_CRUSHER.h"
#include "Skills/SK_EL_ROCK_CRUSHER_ATK.h"
#include "Skills/SK_EL_STONE_RAIN.h"
#include "Skills/SK_MS_BASH.h"
#include "Skills/SK_MS_MAGNUM.h"
#include "Skills/SK_MS_REFLECTSHIELD.h"
#include "Skills/SK_MS_BOWLINGBASH.h"
#include "Skills/SK_MS_PARRYING.h"
#include "Skills/SK_MS_BERSERK.h"
#include "Skills/SK_ML_DEFENDER.h"
#include "Skills/SK_ML_DEVOTION.h"
#include "Skills/SK_MER_MAGNIFICAT.h"
#include "Skills/SK_MER_AUTOBERSERK.h"
#include "Skills/SK_MA_DOUBLE.h"
#include "Skills/SK_MA_SHOWER.h"
#include "Skills/SK_MA_SKIDTRAP.h"
#include "Skills/SK_MA_SANDMAN.h"
#include "Skills/SK_MA_FREEZINGTRAP.h"
#include "Skills/SK_MA_CHARGEARROW.h"
#include "Skills/SK_MA_SHARPSHOOTING.h"
#include "Skills/SK_MA_LANDMINE.h"
#include "Skills/SK_MA_REMOVETRAP.h"
#include "Skills/SK_ML_PIERCE.h"
#include "Skills/SK_ML_BRANDISH.h"
#include "Skills/SK_ML_SPIRALPIERCE.h"
#include "Skills/SK_ML_AUTOGUARD.h"
#include "Skills/SK_MER_QUICKEN.h"
#include "Skills/SK_MER_SIGHT.h"
#include "Skills/SK_MER_PROVOKE.h"
#include "Skills/SK_MER_DECAGI.h"
#include "Skills/SK_MER_LEXDIVINA.h"
#include "Skills/SK_MER_ESTIMATION.h"
#include "Skills/SK_MER_KYRIE.h"
#include "Skills/SK_MER_BLESSING.h"
#include "Skills/SK_MER_INCAGI.h"
#include "Actor.h"
#include "ATTACK_INFO.h"

// OFFSET: 0x006029BE
// FUNCTION: fn_12413
CSkillTypeBaseInfo::CSkillTypeBaseInfo()
{
}

// OFFSET: 0x00616A1C
// FUNCTION: fn_13848
CSkillTypeBaseInfo::~CSkillTypeBaseInfo()
{
}

// OFFSET: 0x00616E32
// FUNCTION: fn_13865
void CSkillTypeBaseInfo::AddSkillType(CSkillTypeInfo* skill)
{
	skill->Init();
	const unsigned short SKID = skill->GetSKID();  // an lvalue key: operator[](const key_type&), the base build's
	m_skillMap[SKID] = skill;
}

// OFFSET: 0x0061C131
// FUNCTION: fn_14149
int CSkillTypeBaseInfo::SaveToFile(const char* fileName)
{
	FILE* fp = fopen(fileName, "wt");
	if (fp == NULL)
		return 0;
	for (std::map<std::string, unsigned short>::const_iterator iter = m_skillNameMap.begin();
		iter != m_skillNameMap.end(); ++iter)
		fprintf(fp, "%s %d\n", iter->first.c_str(), iter->second);
	fclose(fp);
	return 1;
}

#include <set>

// FOLDED: fn_00591
void CSkillTypeBaseInfo::BeginSetSKType()
{
}

// OFFSET: 0x0061C1AD
// FUNCTION: fn_14151
void CSkillTypeBaseInfo::SetSKTyepBase()
{
	BeginSetSKType();
#include "SkillTypeListAsb7.inl"
	InitGDSkill();
	InitHomunSkill();
	InitMercenarySkill();
	InitElementalSkill();
}

// OFFSET: 0x0061903D
// FUNCTION: fn_14093
void CSkillTypeBaseInfo::InitGDSkill()
{
	m_skillNameMap["GD_APPROVAL"] = SKID_GD_APPROVAL;
	AddSkillType(new SK_GD_APPROVAL);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_APPROVAL);
	m_skillNameMap["GD_KAFRACONTRACT"] = SKID_GD_KAFRACONTRACT;
	AddSkillType(new SK_GD_KAFRACONTRACT);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_KAFRACONTRACT);
	m_skillNameMap["GD_GUARDRESEARCH"] = SKID_GD_GUARDRESEARCH;
	AddSkillType(new SK_GD_GUARDRESEARCH);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_GUARDRESEARCH);
	m_skillNameMap["GD_GUARDUP"] = SKID_GD_GUARDUP;
	AddSkillType(new SK_GD_GUARDUP);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_GUARDUP);
	m_skillNameMap["GD_EXTENSION"] = SKID_GD_EXTENSION;
	AddSkillType(new SK_GD_EXTENSION);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_EXTENSION);
	m_skillNameMap["GD_LEADERSHIP"] = SKID_GD_LEADERSHIP;
	AddSkillType(new SK_GD_LEADERSHIP);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_LEADERSHIP);
	m_skillNameMap["GD_GLORYWOUNDS"] = SKID_GD_GLORYWOUNDS;
	AddSkillType(new SK_GD_GLORYWOUNDS);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_GLORYWOUNDS);
	m_skillNameMap["GD_SOULCOLD"] = SKID_GD_SOULCOLD;
	AddSkillType(new SK_GD_SOULCOLD);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_SOULCOLD);
	m_skillNameMap["GD_HAWKEYES"] = SKID_GD_HAWKEYES;
	AddSkillType(new SK_GD_HAWKEYES);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_HAWKEYES);
	m_skillNameMap["GD_BATTLEORDER"] = SKID_GD_BATTLEORDER;
	AddSkillType(new SK_GD_BATTLEORDER);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_BATTLEORDER);
	m_skillNameMap["GD_REGENERATION"] = SKID_GD_REGENERATION;
	AddSkillType(new SK_GD_REGENERATION);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_REGENERATION);
	m_skillNameMap["GD_RESTORE"] = SKID_GD_RESTORE;
	AddSkillType(new SK_GD_RESTORE);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_RESTORE);
	m_skillNameMap["GD_EMERGENCYCALL"] = SKID_GD_EMERGENCYCALL;
	AddSkillType(new SK_GD_EMERGENCYCALL);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_EMERGENCYCALL);
	m_skillNameMap["GD_DEVELOPMENT"] = SKID_GD_DEVELOPMENT;
	AddSkillType(new SK_GD_DEVELOPMENT);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_DEVELOPMENT);
	m_skillNameMap["GD_ITEMEMERGENCYCALL"] = SKID_GD_ITEMEMERGENCYCALL;
	AddSkillType(new SK_GD_ITEMEMERGENCYCALL);
	m_skillNameMap["GD_GUILD_STORAGE"] = SKID_GD_GUILD_STORAGE;
	AddSkillType(new SK_GD_GUILD_STORAGE);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_GUILD_STORAGE);
	m_skillNameMap["GD_EMERGENCY_MOVE"] = SKID_GD_EMERGENCY_MOVE;
	CSkillTypeInfo* skill = new SK_GD_EMERGENCY_MOVE;
	skill->SetSKID(SKID_GD_EMERGENCY_MOVE);
	AddSkillType(skill);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_EMERGENCY_MOVE);
	m_skillNameMap["GD_CHARGESHOUT_FLAG"] = SKID_GD_CHARGESHOUT_FLAG;
	skill = new SK_GD_CHARGESHOUT_FLAG;
	skill->SetSKID(SKID_GD_CHARGESHOUT_FLAG);
	AddSkillType(skill);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_CHARGESHOUT_FLAG);
	m_skillNameMap["GD_CHARGESHOUT_BEATING"] = SKID_GD_CHARGESHOUT_BEATING;
	skill = new SK_GD_CHARGESHOUT_BEATING;
	skill->SetSKID(SKID_GD_CHARGESHOUT_BEATING);
	AddSkillType(skill);
	g_ZGuildMgr.AddGuildSkillID(SKID_GD_CHARGESHOUT_BEATING);
}

// OFFSET: 0x00619A6A
// FUNCTION: fn_14094
void CSkillTypeBaseInfo::InitHomunSkill()
{
	CSkillTypeInfo* skill = NULL;
	m_skillNameMap["HLIF_HEAL"] = SKID_HLIF_HEAL;
	AddSkillType(new SK_HLIF_HEAL);
	m_skillNameMap["HLIF_AVOID"] = SKID_HLIF_AVOID;
	AddSkillType(new SK_HLIF_AVOID);
	m_skillNameMap["HLIF_BRAIN"] = SKID_HLIF_BRAIN;
	AddSkillType(new SK_HLIF_BRAIN);
	m_skillNameMap["HLIF_CHANGE"] = SKID_HLIF_CHANGE;
	AddSkillType(new SK_HLIF_CHANGE);
	m_skillNameMap["HAMI_CASTLE"] = SKID_HAMI_CASTLE;
	AddSkillType(new SK_HAMI_CASTLE);
	m_skillNameMap["HAMI_DEFENCE"] = SKID_HAMI_DEFENCE;
	AddSkillType(new SK_HAMI_DEFENCE);
	m_skillNameMap["HAMI_SKIN"] = SKID_HAMI_SKIN;
	AddSkillType(new SK_HAMI_SKIN);
	m_skillNameMap["HAMI_BLOODLUST"] = SKID_HAMI_BLOODLUST;
	AddSkillType(new SK_HAMI_BLOODLUST);
	m_skillNameMap["HFLI_MOON"] = SKID_HFLI_MOON;
	AddSkillType(new SK_HFLI_MOON);
	m_skillNameMap["HFLI_FLEET"] = SKID_HFLI_FLEET;
	AddSkillType(new SK_HFLI_FLEET);
	m_skillNameMap["HFLI_SPEED"] = SKID_HFLI_SPEED;
	AddSkillType(new SK_HFLI_SPEED);
	m_skillNameMap["HFLI_SBR44"] = SKID_HFLI_SBR44;
	AddSkillType(new SK_HFLI_SBR44);
	m_skillNameMap["HVAN_CAPRICE"] = SKID_HVAN_CAPRICE;
	AddSkillType(new SK_HVAN_CAPRICE);
	m_skillNameMap["HVAN_CHAOTIC"] = SKID_HVAN_CHAOTIC;
	AddSkillType(new SK_HVAN_CHAOTIC);
	m_skillNameMap["HVAN_INSTRUCT"] = SKID_HVAN_INSTRUCT;
	AddSkillType(new SK_HVAN_INSTRUCT);
	m_skillNameMap["HVAN_EXPLOSION"] = SKID_HVAN_EXPLOSION;
	AddSkillType(new SK_HVAN_EXPLOSION);
	m_skillNameMap["MUTATION_BASEJOB"] = SKID_MUTATION_BASEJOB;
	skill = new SK_MUTATION_BASEJOB;
	skill->SetSKID(SKID_MUTATION_BASEJOB);
	AddSkillType(skill);
	m_skillNameMap["MH_SUMMON_LEGION"] = SKID_MH_SUMMON_LEGION;
	skill = new SK_MH_SUMMON_LEGION;
	skill->SetSKID(SKID_MH_SUMMON_LEGION);
	AddSkillType(skill);
	m_skillNameMap["MH_NEEDLE_OF_PARALYZE"] = SKID_MH_NEEDLE_OF_PARALYZE;
	skill = new SK_MH_NEEDLE_OF_PARALYZE;
	skill->SetSKID(SKID_MH_NEEDLE_OF_PARALYZE);
	AddSkillType(skill);
	m_skillNameMap["MH_POISON_MIST"] = SKID_MH_POISON_MIST;
	skill = new SK_MH_POISON_MIST;
	skill->SetSKID(SKID_MH_POISON_MIST);
	AddSkillType(skill);
	m_skillNameMap["MH_PAIN_KILLER"] = SKID_MH_PAIN_KILLER;
	skill = new SK_MH_PAIN_KILLER;
	skill->SetSKID(SKID_MH_PAIN_KILLER);
	AddSkillType(skill);
	m_skillNameMap["MH_LIGHT_OF_REGENE"] = SKID_MH_LIGHT_OF_REGENE;
	skill = new SK_MH_LIGHT_OF_REGENE;
	skill->SetSKID(SKID_MH_LIGHT_OF_REGENE);
	AddSkillType(skill);
	m_skillNameMap["MH_OVERED_BOOST"] = SKID_MH_OVERED_BOOST;
	skill = new SK_MH_OVERED_BOOST;
	skill->SetSKID(SKID_MH_OVERED_BOOST);
	AddSkillType(skill);
	m_skillNameMap["MH_ERASER_CUTTER"] = SKID_MH_ERASER_CUTTER;
	skill = new SK_MH_ERASER_CUTTER;
	skill->SetSKID(SKID_MH_ERASER_CUTTER);
	AddSkillType(skill);
	m_skillNameMap["MH_XENO_SLASHER"] = SKID_MH_XENO_SLASHER;
	skill = new SK_MH_XENO_SLASHER;
	skill->SetSKID(SKID_MH_XENO_SLASHER);
	AddSkillType(skill);
	m_skillNameMap["MH_SILENT_BREEZE"] = SKID_MH_SILENT_BREEZE;
	skill = new SK_MH_SILENT_BREEZE;
	skill->SetSKID(SKID_MH_SILENT_BREEZE);
	AddSkillType(skill);
	m_skillNameMap["MH_STYLE_CHANGE"] = SKID_MH_STYLE_CHANGE;
	skill = new SK_MH_STYLE_CHANGE;
	skill->SetSKID(SKID_MH_STYLE_CHANGE);
	AddSkillType(skill);
	m_skillNameMap["MH_SONIC_CLAW"] = SKID_MH_SONIC_CLAW;
	skill = new SK_MH_SONIC_CLAW;
	skill->SetSKID(SKID_MH_SONIC_CLAW);
	AddSkillType(skill);
	m_skillNameMap["MH_SILVERVEIN_RUSH"] = SKID_MH_SILVERVEIN_RUSH;
	skill = new SK_MH_SILVERVEIN_RUSH;
	skill->SetSKID(SKID_MH_SILVERVEIN_RUSH);
	AddSkillType(skill);
	m_skillNameMap["MH_MIDNIGHT_FRENZY"] = SKID_MH_MIDNIGHT_FRENZY;
	skill = new SK_MH_MIDNIGHT_FRENZY;
	skill->SetSKID(SKID_MH_MIDNIGHT_FRENZY);
	AddSkillType(skill);
	m_skillNameMap["MH_STAHL_HORN"] = SKID_MH_STAHL_HORN;
	skill = new SK_MH_STAHL_HORN;
	skill->SetSKID(SKID_MH_STAHL_HORN);
	AddSkillType(skill);
	m_skillNameMap["MH_GOLDENE_FERSE"] = SKID_MH_GOLDENE_FERSE;
	skill = new SK_MH_GOLDENE_FERSE;
	skill->SetSKID(SKID_MH_GOLDENE_FERSE);
	AddSkillType(skill);
	m_skillNameMap["MH_STEINWAND"] = SKID_MH_STEINWAND;
	skill = new SK_MH_STEINWAND;
	skill->SetSKID(SKID_MH_STEINWAND);
	AddSkillType(skill);
	m_skillNameMap["MH_HEILIGE_STANGE"] = SKID_MH_HEILIGE_STANGE;
	skill = new SK_MH_HEILIGE_STANGE;
	skill->SetSKID(SKID_MH_HEILIGE_STANGE);
	AddSkillType(skill);
	m_skillNameMap["MH_ANGRIFFS_MODUS"] = SKID_MH_ANGRIFFS_MODUS;
	skill = new SK_MH_ANGRIFFS_MODUS;
	skill->SetSKID(SKID_MH_ANGRIFFS_MODUS);
	AddSkillType(skill);
	m_skillNameMap["MH_TINDER_BREAKER"] = SKID_MH_TINDER_BREAKER;
	skill = new SK_MH_TINDER_BREAKER;
	skill->SetSKID(SKID_MH_TINDER_BREAKER);
	AddSkillType(skill);
	m_skillNameMap["MH_CBC"] = SKID_MH_CBC;
	skill = new SK_MH_CBC;
	skill->SetSKID(SKID_MH_CBC);
	AddSkillType(skill);
	m_skillNameMap["MH_EQC"] = SKID_MH_EQC;
	skill = new SK_MH_EQC;
	skill->SetSKID(SKID_MH_EQC);
	AddSkillType(skill);
	m_skillNameMap["MH_MAGMA_FLOW"] = SKID_MH_MAGMA_FLOW;
	skill = new SK_MH_MAGMA_FLOW;
	skill->SetSKID(SKID_MH_MAGMA_FLOW);
	AddSkillType(skill);
	m_skillNameMap["MH_GRANITIC_ARMOR"] = SKID_MH_GRANITIC_ARMOR;
	skill = new SK_MH_GRANITIC_ARMOR;
	skill->SetSKID(SKID_MH_GRANITIC_ARMOR);
	AddSkillType(skill);
	m_skillNameMap["MH_LAVA_SLIDE"] = SKID_MH_LAVA_SLIDE;
	skill = new SK_MH_LAVA_SLIDE;
	skill->SetSKID(SKID_MH_LAVA_SLIDE);
	AddSkillType(skill);
	m_skillNameMap["MH_PYROCLASTIC"] = SKID_MH_PYROCLASTIC;
	skill = new SK_MH_PYROCLASTIC;
	skill->SetSKID(SKID_MH_PYROCLASTIC);
	AddSkillType(skill);
	m_skillNameMap["MH_VOLCANIC_ASH"] = SKID_MH_VOLCANIC_ASH;
	skill = new SK_MH_VOLCANIC_ASH;
	skill->SetSKID(SKID_MH_VOLCANIC_ASH);
	AddSkillType(skill);
}

// OFFSET: 0x00617CA9
// FUNCTION: fn_14092
void CSkillTypeBaseInfo::InitElementalSkill()
{
	CSkillTypeInfo* skill = NULL;
	m_skillNameMap["EL_CIRCLE_OF_FIRE"] = SKID_EL_CIRCLE_OF_FIRE;
	skill = new SK_EL_CIRCLE_OF_FIRE;
	skill->SetSKID(SKID_EL_CIRCLE_OF_FIRE);
	AddSkillType(skill);
	m_skillNameMap["EL_FIRE_CLOAK"] = SKID_EL_FIRE_CLOAK;
	skill = new SK_EL_FIRE_CLOAK;
	skill->SetSKID(SKID_EL_FIRE_CLOAK);
	AddSkillType(skill);
	m_skillNameMap["EL_FIRE_MANTLE"] = SKID_EL_FIRE_MANTLE;
	skill = new SK_EL_FIRE_MANTLE;
	skill->SetSKID(SKID_EL_FIRE_MANTLE);
	AddSkillType(skill);
	m_skillNameMap["EL_WATER_SCREEN"] = SKID_EL_WATER_SCREEN;
	skill = new SK_EL_WATER_SCREEN;
	skill->SetSKID(SKID_EL_WATER_SCREEN);
	AddSkillType(skill);
	m_skillNameMap["EL_WATER_DROP"] = SKID_EL_WATER_DROP;
	skill = new SK_EL_WATER_DROP;
	skill->SetSKID(SKID_EL_WATER_DROP);
	AddSkillType(skill);
	m_skillNameMap["EL_WATER_BARRIER"] = SKID_EL_WATER_BARRIER;
	skill = new SK_EL_WATER_BARRIER;
	skill->SetSKID(SKID_EL_WATER_BARRIER);
	AddSkillType(skill);
	m_skillNameMap["EL_WIND_STEP"] = SKID_EL_WIND_STEP;
	skill = new SK_EL_WIND_STEP;
	skill->SetSKID(SKID_EL_WIND_STEP);
	AddSkillType(skill);
	m_skillNameMap["EL_WIND_CURTAIN"] = SKID_EL_WIND_CURTAIN;
	skill = new SK_EL_WIND_CURTAIN;
	skill->SetSKID(SKID_EL_WIND_CURTAIN);
	AddSkillType(skill);
	m_skillNameMap["EL_ZEPHYR"] = SKID_EL_ZEPHYR;
	skill = new SK_EL_ZEPHYR;
	skill->SetSKID(SKID_EL_ZEPHYR);
	AddSkillType(skill);
	m_skillNameMap["EL_SOLID_SKIN"] = SKID_EL_SOLID_SKIN;
	skill = new SK_EL_SOLID_SKIN;
	skill->SetSKID(SKID_EL_SOLID_SKIN);
	AddSkillType(skill);
	m_skillNameMap["EL_STONE_SHIELD"] = SKID_EL_STONE_SHIELD;
	skill = new SK_EL_STONE_SHIELD;
	skill->SetSKID(SKID_EL_STONE_SHIELD);
	AddSkillType(skill);
	m_skillNameMap["EL_POWER_OF_GAIA"] = SKID_EL_POWER_OF_GAIA;
	skill = new SK_EL_POWER_OF_GAIA;
	skill->SetSKID(SKID_EL_POWER_OF_GAIA);
	AddSkillType(skill);
	m_skillNameMap["EL_PYROTECHNIC"] = SKID_EL_PYROTECHNIC;
	skill = new SK_EL_PYROTECHNIC;
	skill->SetSKID(SKID_EL_PYROTECHNIC);
	AddSkillType(skill);
	m_skillNameMap["EL_HEATER"] = SKID_EL_HEATER;
	skill = new SK_EL_HEATER;
	skill->SetSKID(SKID_EL_HEATER);
	AddSkillType(skill);
	m_skillNameMap["EL_TROPIC"] = SKID_EL_TROPIC;
	skill = new SK_EL_TROPIC;
	skill->SetSKID(SKID_EL_TROPIC);
	AddSkillType(skill);
	m_skillNameMap["EL_AQUAPLAY"] = SKID_EL_AQUAPLAY;
	skill = new SK_EL_AQUAPLAY;
	skill->SetSKID(SKID_EL_AQUAPLAY);
	AddSkillType(skill);
	m_skillNameMap["EL_COOLER"] = SKID_EL_COOLER;
	skill = new SK_EL_COOLER;
	skill->SetSKID(SKID_EL_COOLER);
	AddSkillType(skill);
	m_skillNameMap["EL_CHILLY_AIR"] = SKID_EL_CHILLY_AIR;
	skill = new SK_EL_CHILLY_AIR;
	skill->SetSKID(SKID_EL_CHILLY_AIR);
	AddSkillType(skill);
	m_skillNameMap["EL_GUST"] = SKID_EL_GUST;
	skill = new SK_EL_GUST;
	skill->SetSKID(SKID_EL_GUST);
	AddSkillType(skill);
	m_skillNameMap["EL_BLAST"] = SKID_EL_BLAST;
	skill = new SK_EL_BLAST;
	skill->SetSKID(SKID_EL_BLAST);
	AddSkillType(skill);
	m_skillNameMap["EL_WILD_STORM"] = SKID_EL_WILD_STORM;
	skill = new SK_EL_WILD_STORM;
	skill->SetSKID(SKID_EL_WILD_STORM);
	AddSkillType(skill);
	m_skillNameMap["EL_PETROLOGY"] = SKID_EL_PETROLOGY;
	skill = new SK_EL_PETROLOGY;
	skill->SetSKID(SKID_EL_PETROLOGY);
	AddSkillType(skill);
	m_skillNameMap["EL_CURSED_SOIL"] = SKID_EL_CURSED_SOIL;
	skill = new SK_EL_CURSED_SOIL;
	skill->SetSKID(SKID_EL_CURSED_SOIL);
	AddSkillType(skill);
	m_skillNameMap["EL_UPHEAVAL"] = SKID_EL_UPHEAVAL;
	skill = new SK_EL_UPHEAVAL;
	skill->SetSKID(SKID_EL_UPHEAVAL);
	AddSkillType(skill);
	m_skillNameMap["EL_FIRE_ARROW"] = SKID_EL_FIRE_ARROW;
	skill = new SK_EL_FIRE_ARROW;
	skill->SetSKID(SKID_EL_FIRE_ARROW);
	AddSkillType(skill);
	m_skillNameMap["EL_FIRE_BOMB"] = SKID_EL_FIRE_BOMB;
	skill = new SK_EL_FIRE_BOMB;
	skill->SetSKID(SKID_EL_FIRE_BOMB);
	AddSkillType(skill);
	m_skillNameMap["EL_FIRE_BOMB_ATK"] = SKID_EL_FIRE_BOMB_ATK;
	skill = new SK_EL_FIRE_BOMB_ATK;
	skill->SetSKID(SKID_EL_FIRE_BOMB_ATK);
	AddSkillType(skill);
	m_skillNameMap["EL_FIRE_WAVE"] = SKID_EL_FIRE_WAVE;
	skill = new SK_EL_FIRE_WAVE;
	skill->SetSKID(SKID_EL_FIRE_WAVE);
	AddSkillType(skill);
	m_skillNameMap["EL_FIRE_WAVE_ATK"] = SKID_EL_FIRE_WAVE_ATK;
	skill = new SK_EL_FIRE_WAVE_ATK;
	skill->SetSKID(SKID_EL_FIRE_WAVE_ATK);
	AddSkillType(skill);
	m_skillNameMap["EL_ICE_NEEDLE"] = SKID_EL_ICE_NEEDLE;
	skill = new SK_EL_ICE_NEEDLE;
	skill->SetSKID(SKID_EL_ICE_NEEDLE);
	AddSkillType(skill);
	m_skillNameMap["EL_WATER_SCREW"] = SKID_EL_WATER_SCREW;
	skill = new SK_EL_WATER_SCREW;
	skill->SetSKID(SKID_EL_WATER_SCREW);
	AddSkillType(skill);
	m_skillNameMap["EL_WATER_SCREW_ATK"] = SKID_EL_WATER_SCREW_ATK;
	skill = new SK_EL_WATER_SCREW_ATK;
	skill->SetSKID(SKID_EL_WATER_SCREW_ATK);
	AddSkillType(skill);
	m_skillNameMap["EL_TIDAL_WEAPON"] = SKID_EL_TIDAL_WEAPON;
	skill = new SK_EL_TIDAL_WEAPON;
	skill->SetSKID(SKID_EL_TIDAL_WEAPON);
	AddSkillType(skill);
	m_skillNameMap["EL_WIND_SLASH"] = SKID_EL_WIND_SLASH;
	skill = new SK_EL_WIND_SLASH;
	skill->SetSKID(SKID_EL_WIND_SLASH);
	AddSkillType(skill);
	m_skillNameMap["EL_HURRICANE"] = SKID_EL_HURRICANE;
	skill = new SK_EL_HURRICANE;
	skill->SetSKID(SKID_EL_HURRICANE);
	AddSkillType(skill);
	m_skillNameMap["EL_HURRICANE_ATK"] = SKID_EL_HURRICANE_ATK;
	skill = new SK_EL_HURRICANE_ATK;
	skill->SetSKID(SKID_EL_HURRICANE_ATK);
	AddSkillType(skill);
	m_skillNameMap["EL_TYPOON_MIS"] = SKID_EL_TYPOON_MIS;
	skill = new SK_EL_TYPOON_MIS;
	skill->SetSKID(SKID_EL_TYPOON_MIS);
	AddSkillType(skill);
	m_skillNameMap["EL_TYPOON_MIS_ATK"] = SKID_EL_TYPOON_MIS_ATK;
	skill = new SK_EL_TYPOON_MIS_ATK;
	skill->SetSKID(SKID_EL_TYPOON_MIS_ATK);
	AddSkillType(skill);
	m_skillNameMap["EL_STONE_HAMMER"] = SKID_EL_STONE_HAMMER;
	skill = new SK_EL_STONE_HAMMER;
	skill->SetSKID(SKID_EL_STONE_HAMMER);
	AddSkillType(skill);
	m_skillNameMap["EL_ROCK_CRUSHER"] = SKID_EL_ROCK_CRUSHER;
	skill = new SK_EL_ROCK_CRUSHER;
	skill->SetSKID(SKID_EL_ROCK_CRUSHER);
	AddSkillType(skill);
	m_skillNameMap["EL_ROCK_CRUSHER_ATK"] = SKID_EL_ROCK_CRUSHER_ATK;
	skill = new SK_EL_ROCK_CRUSHER_ATK;
	skill->SetSKID(SKID_EL_ROCK_CRUSHER_ATK);
	AddSkillType(skill);
	m_skillNameMap["EL_STONE_RAIN"] = SKID_EL_STONE_RAIN;
	skill = new SK_EL_STONE_RAIN;
	skill->SetSKID(SKID_EL_STONE_RAIN);
	AddSkillType(skill);
}

// OFFSET: 0x0061ADB5
// FUNCTION: fn_14095
void CSkillTypeBaseInfo::InitMercenarySkill()
{
	m_skillNameMap["MS_BASH"] = SKID_MS_BASH;
	AddSkillType(new SK_MS_BASH);
	m_skillNameMap["MS_MAGNUM"] = SKID_MS_MAGNUM;
	AddSkillType(new SK_MS_MAGNUM);
	m_skillNameMap["MS_REFLECTSHIELD"] = SKID_MS_REFLECTSHIELD;
	AddSkillType(new SK_MS_REFLECTSHIELD);
	m_skillNameMap["MS_BOWLINGBASH"] = SKID_MS_BOWLINGBASH;
	CSkillTypeInfo* skill = new SK_MS_BOWLINGBASH;
	skill->SetSKID(SKID_MS_BOWLINGBASH);
	AddSkillType(skill);
	m_skillNameMap["MS_PARRYING"] = SKID_MS_PARRYING;
	AddSkillType(new SK_MS_PARRYING);
	m_skillNameMap["MS_BERSERK"] = SKID_MS_BERSERK;
	AddSkillType(new SK_MS_BERSERK);
	m_skillNameMap["ML_DEFENDER"] = SKID_ML_DEFENDER;
	AddSkillType(new SK_ML_DEFENDER);
	m_skillNameMap["ML_DEVOTION"] = SKID_ML_DEVOTION;
	AddSkillType(new SK_ML_DEVOTION);
	m_skillNameMap["MER_MAGNIFICAT"] = SKID_MER_MAGNIFICAT;
	AddSkillType(new SK_MER_MAGNIFICAT);
	m_skillNameMap["MER_AUTOBERSERK"] = SKID_MER_AUTOBERSERK;
	AddSkillType(new SK_MER_AUTOBERSERK);
	m_skillNameMap["MA_DOUBLE"] = SKID_MA_DOUBLE;
	AddSkillType(new SK_MA_DOUBLE);
	m_skillNameMap["MA_SHOWER"] = SKID_MA_SHOWER;
	AddSkillType(new SK_MA_SHOWER);
	m_skillNameMap["MA_SKIDTRAP"] = SKID_MA_SKIDTRAP;
	AddSkillType(new SK_MA_SKIDTRAP);
	m_skillNameMap["MA_SANDMAN"] = SKID_MA_SANDMAN;
	AddSkillType(new SK_MA_SANDMAN);
	m_skillNameMap["MA_FREEZINGTRAP"] = SKID_MA_FREEZINGTRAP;
	AddSkillType(new SK_MA_FREEZINGTRAP);
	m_skillNameMap["MA_CHARGEARROW"] = SKID_MA_CHARGEARROW;
	AddSkillType(new SK_MA_CHARGEARROW);
	m_skillNameMap["MA_SHARPSHOOTING"] = SKID_MA_SHARPSHOOTING;
	AddSkillType(new SK_MA_SHARPSHOOTING);
	m_skillNameMap["MA_LANDMINE"] = SKID_MA_LANDMINE;
	AddSkillType(new SK_MA_LANDMINE);
	m_skillNameMap["MA_REMOVETRAP"] = SKID_MA_REMOVETRAP;
	AddSkillType(new SK_MA_REMOVETRAP);
	m_skillNameMap["ML_PIERCE"] = SKID_ML_PIERCE;
	AddSkillType(new SK_ML_PIERCE);
	m_skillNameMap["ML_BRANDISH"] = SKID_ML_BRANDISH;
	AddSkillType(new SK_ML_BRANDISH);
	m_skillNameMap["ML_SPIRALPIERCE"] = SKID_ML_SPIRALPIERCE;
	AddSkillType(new SK_ML_SPIRALPIERCE);
	m_skillNameMap["ML_AUTOGUARD"] = SKID_ML_AUTOGUARD;
	AddSkillType(new SK_ML_AUTOGUARD);
	m_skillNameMap["MER_QUICKEN"] = SKID_MER_QUICKEN;
	AddSkillType(new SK_MER_QUICKEN);
	m_skillNameMap["MER_SIGHT"] = SKID_MER_SIGHT;
	AddSkillType(new SK_MER_SIGHT);
	m_skillNameMap["MER_PROVOKE"] = SKID_MER_PROVOKE;
	AddSkillType(new SK_MER_PROVOKE);
	m_skillNameMap["MER_DECAGI"] = SKID_MER_DECAGI;
	AddSkillType(new SK_MER_DECAGI);
	m_skillNameMap["MER_LEXDIVINA"] = SKID_MER_LEXDIVINA;
	AddSkillType(new SK_MER_LEXDIVINA);
	m_skillNameMap["MER_ESTIMATION"] = SKID_MER_ESTIMATION;
	AddSkillType(new SK_MER_ESTIMATION);
	m_skillNameMap["MER_KYRIE"] = SKID_MER_KYRIE;
	AddSkillType(new SK_MER_KYRIE);
	m_skillNameMap["MER_BLESSING"] = SKID_MER_BLESSING;
	AddSkillType(new SK_MER_BLESSING);
	m_skillNameMap["MER_INCAGI"] = SKID_MER_INCAGI;
	AddSkillType(new SK_MER_INCAGI);
	m_skillNameMap["MER_INVINCIBLEOFF2"] = SKID_MER_INVINCIBLEOFF2;  // ASB6 0x5c90cc
	AddSkillType(new SK_MER_INVINCIBLEOFF2);
}

// OFFSET: 0x00617AC5
// FUNCTION: fn_14070
void SK_MA_FREEZINGTRAP::Init()
{
	SK_HT_FREEZINGTRAP::Init();
	m_SKID = SKID_MA_FREEZINGTRAP;
}

// OFFSET: 0x00617ADB
// FUNCTION: fn_14071
void SK_MA_LANDMINE::Init()
{
	SK_HT_LANDMINE::Init();
	m_SKID = SKID_MA_LANDMINE;
}

// OFFSET: 0x00617AF1
// FUNCTION: fn_14072
void SK_MA_REMOVETRAP::Init()
{
	SK_HT_REMOVETRAP::Init();
	m_SKID = SKID_MA_REMOVETRAP;
}

// OFFSET: 0x00617B07
// FUNCTION: fn_14073
void SK_MA_SANDMAN::Init()
{
	SK_HT_SANDMAN::Init();
	m_SKID = SKID_MA_SANDMAN;
}

// OFFSET: 0x00617B1D
// FUNCTION: fn_14074
void SK_MA_SKIDTRAP::Init()
{
	SK_HT_SKIDTRAP::Init();
	m_SKID = SKID_MA_SKIDTRAP;
}

// OFFSET: 0x00617B33
// FUNCTION: fn_14075
void SK_MER_AUTOBERSERK::Init()
{
	SK_SM_AUTOBERSERK::Init();
	m_SKID = SKID_MER_AUTOBERSERK;
}

// OFFSET: 0x00617B49
// FUNCTION: fn_14076
void SK_MER_BLESSING::Init()
{
	SK_AL_BLESSING::Init();
	m_SKID = SKID_MER_BLESSING;
}

// OFFSET: 0x00617B5F
// FUNCTION: fn_14077
void SK_MER_DECAGI::Init()
{
	SK_AL_DECAGI::Init();
	m_SKID = SKID_MER_DECAGI;
}

// OFFSET: 0x00617B75
// FUNCTION: fn_14078
void SK_MER_ESTIMATION::Init()
{
	SK_WZ_ESTIMATION::Init();
	m_SKID = SKID_MER_ESTIMATION;
}

// OFFSET: 0x00617B8B
// FUNCTION: fn_14079
void SK_MER_INCAGI::Init()
{
	SK_AL_INCAGI::Init();
	m_SKID = SKID_MER_INCAGI;
}

// OFFSET: 0x00617BA1
// FUNCTION: fn_14080
void SK_MER_KYRIE::Init()
{
	SK_PR_KYRIE::Init();
	m_SKID = SKID_MER_KYRIE;
}

// OFFSET: 0x00617BB7
// FUNCTION: fn_14081
void SK_MER_LEXDIVINA::Init()
{
	SK_PR_LEXDIVINA::Init();
	m_SKID = SKID_MER_LEXDIVINA;
}

// OFFSET: 0x00617BCD
// FUNCTION: fn_14082
void SK_MER_MAGNIFICAT::Init()
{
	SK_PR_MAGNIFICAT::Init();
	m_SKID = SKID_MER_MAGNIFICAT;
}

// OFFSET: 0x00617BE3
// FUNCTION: fn_14083
void SK_MER_PROVOKE::Init()
{
	SK_SM_PROVOKE::Init();
	m_SKID = SKID_MER_PROVOKE;
}

// OFFSET: 0x00617BF9
// FUNCTION: fn_14084
void SK_MER_QUICKEN::Init()
{
	SK_KN_TWOHANDQUICKEN::Init();
	m_SKID = SKID_MER_QUICKEN;
}

// OFFSET: 0x00617C0F
// FUNCTION: fn_14085
void SK_MER_SIGHT::Init()
{
	SK_MG_SIGHT::Init();
	m_SKID = SKID_MER_SIGHT;
}

// OFFSET: 0x00617C25
// FUNCTION: fn_14086
void SK_ML_AUTOGUARD::Init()
{
	SK_CR_AUTOGUARD::Init();
	m_SKID = SKID_ML_AUTOGUARD;
}

// OFFSET: 0x00617C3B
// FUNCTION: fn_14087
void SK_ML_DEFENDER::Init()
{
	SK_CR_DEFENDER::Init();
	m_SKID = SKID_ML_DEFENDER;
}

// OFFSET: 0x00617C51
// FUNCTION: fn_14088
void SK_ML_DEVOTION::Init()
{
	SK_CR_DEVOTION::Init();
	m_SKID = SKID_ML_DEVOTION;
}

// OFFSET: 0x00617C67
// FUNCTION: fn_14089
void SK_MS_BERSERK::Init()
{
	SK_LK_BERSERK::Init();
	m_SKID = SKID_MS_BERSERK;
}

// OFFSET: 0x00617C7D
// FUNCTION: fn_14090
void SK_MS_PARRYING::Init()
{
	SK_LK_PARRYING::Init();
	m_SKID = SKID_MS_PARRYING;
}

// OFFSET: 0x00617C93
// FUNCTION: fn_14091
void SK_MS_REFLECTSHIELD::Init()
{
	SK_CR_REFLECTSHIELD::Init();
	m_SKID = SKID_MS_REFLECTSHIELD;
}

// SK_WL_SUMMON::GetMaxSummonNum: 5 summoned spheres, whatever the level. The base build keeps it out of line here; its
// ICF folds it with the getters that return 5, and GetEmptyEFST calls it without an argument.
// FOLDED: fn_13887
__declspec(noinline) int SK_WL_SUMMON::GetMaxSummonNum(int in_SKLevel)
{
	return 5;
}

// folded in the base build, bytes read from its twin
// FOLDED: fn_00180
__declspec(noinline) int CActor::GetAttackFinalDamage(ATTACK_INFO*)
{
	return 0;
}

// FOLDED: fn_00180
__declspec(noinline) int CActor::GetModifiedTargetItemMDEF2(CCharacter*)
{
	return 0;
}

// FOLDED: fn_00180
__declspec(noinline) int CActor::GetAdditionalSkillSPCost(const int)
{
	return 0;
}
