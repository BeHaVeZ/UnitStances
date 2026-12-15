# Unit Stances

Arma Reforger mod that lets a Game Master give AI groups a stance from the right-click menu.

| Stance | Behavior |
|---|---|
| Assault | Harder to pin, dashes more often and further, keeps going to its waypoint, uses grenades and launchers often |
| Balanced | Base game AI (default) |
| Hold | Fights from its position without chasing, uses grenades and launchers often |

## Use it in another mod

1. Add the GUID `3C3FFBE252C18C44` to `Dependencies` in your `addon.gproj`.
2. Optional: add a `UST_SettingsComponent` to an entity in your world to change the default stance and the tuning values. Without it the defaults in `UST_Settings` apply.

From script:

```
SCR_AIGroup group;
group.UST_SetStance_S(UST_EStance.ASSAULT); // server only
UST_Stances.GetName(group.UST_GetStance());
```
