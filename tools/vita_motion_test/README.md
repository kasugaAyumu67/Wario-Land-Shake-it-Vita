# Vita motion test

Mide los ejes de movimiento del Vita para calibrar `vita_motion.cpp`.

## Obtener el VPK
1. Sube el repo a GitHub (el workflow está en `.github/workflows/motion-test.yml`).
2. En la pestaña Actions, ejecuta `motion-test` (Run workflow).
3. Descarga el artefacto `vita-motion-test` y saca el `.vpk`.
4. Instálalo con VitaShell (envía el VPK por FTP o USB y ábrelo desde VitaShell).

## Uso
- X empieza a grabar, O para, START sale.
- Sujeta el Vita de lado (botones arriba, pantalla hacia ti), graba, inclina a izquierda/derecha
  y adelante/atrás, y gira rápido.
- Copia `ux0:data/motion_log.csv` a tu PC (VitaShell o FTP) y pásamelo.
