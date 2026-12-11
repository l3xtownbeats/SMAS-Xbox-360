# 0048 — Silenciar la música del menú de All-Stars

- **Fecha:** 2026-12-11
- **Objetivo:** quitar la música de fondo del launcher y del menú general de Super Mario All-Stars, sin quitar efectos de sonido ni música durante los cuatro juegos.
- **Hecho:** el launcher conserva sus SFX con la ganancia musical a cero. Mientras `GameId::Menu` está activo, la música SPC y la pista MSU-1 quedan silenciadas; al entrar en SMB1, The Lost Levels, SMB2 o SMB3 se restablecen las ganancias configuradas.
- **Ficheros:** `SuperMarioAllStars-main/src/app/app.cpp`, este registro y `docs/CHANGELOG.md`.
- **Prueba:** ninguna. Revisión del cambio de código; no se compiló el XEX ni se ejecutó en Xenia o en una consola.
- **Estado:** bloqueado, pendiente de compilar con el toolchain xSDK y comprobar en Xbox 360.
- **Siguientes pasos:** integrar el cambio en la build rusa build54 sin perder la localización; comprobar menú silencioso, SFX activos y música restaurada dentro de cada juego.
