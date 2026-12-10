# 0048: Seleccionar la interfaz de audio de Xenon en la App

Fecha: 2026-12-11

## Objetivo
Hacer que todos los módulos de la App usen la misma declaración de `Audio` que implementa SDL3 en Xbox 360, para compilar la bufferización temporal del preview del launcher sin alterar Android ni Windows.

## Hecho
- `src/app/audio.h` selecciona `platform/xenon/audio_sdl3.h` cuando está definido `SMAS_XENON`.
- Android conserva `platform/android/audio_sdl.h`; Windows conserva su implementación XAudio2.
- La causa del fallo de CI #53 quedó identificada: `launcher.cpp` veía la clase Android `Audio`, que no declara `setPreviewBuffering`, aunque el backend Xenon sí implementa ese método.

## Archivos
- `SuperMarioAllStars-main/src/app/audio.h`
- `docs/tasks/0048-xenon-audio-header.md`
- `docs/CHANGELOG.md`

## Pruebas
- El log del CI #53 confirma el error de compilación en `launcher.cpp:332` por la declaración equivocada de `Audio`.
- Esta corrección queda pendiente de una nueva compilación de CI.
- No se ha ejecutado una prueba física en Xbox 360 con esta revisión.

## Estado
Pendiente de CI y de prueba en consola.

## Siguiente
Comprobar el build Xbox 360; si compila, medir los underruns de la música del launcher y verificar que al entrar en un juego se restaura la latencia configurada.
