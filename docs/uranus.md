# Uranus sources and rendering

Uranus appears pale blue-green in visible light because methane absorbs red
light. Its rotation axis is tilted 97.77 degrees relative to its orbital normal,
and its actual rotation period is approximately 17 hours.

- [NASA Uranus facts](https://science.nasa.gov/uranus/facts/)
- [ESA Uranus physical parameters](https://sci.esa.int/web/solar-system/-/uranus)

This World and the Uranus stop in Solar System Journey share a procedural
interpretation of Webb's near-infrared view. A high northern viewing angle
shows the bright seasonal hood, the polar cap and the narrow equatorial rings,
including the faint inner dust. The globe is slightly oblate (25,559 km
equatorial radius and 24,973 km polar radius). Ring brightness and the
blue-white palette are artistic, not visible-light colors or calibrated
measurements. The fixed view is not a current ephemeris; moons and background
galaxies from the Webb images are not projected into the scene.

The reference observations were made on September 4, 2023 and published on
December 18, 2023:

- [NASA Webb NIRCam close-up](https://science.nasa.gov/asset/webb/uranus-close-up-nircam-image/)
- [NASA Webb NIRCam wide field](https://science.nasa.gov/asset/webb/uranus-wide-nircam-image/)

Image credit: NASA, ESA, CSA, STScI. Image processing: Alyssa Pagan and
Macarena Garcia Marin (STScI). The photos are linked as references, not
redistributed or used as rotating globe textures.

Rotation is accelerated to one turn per 15 minutes at default Movement. Movement
scales both body rotation and cloud drift; zero freezes animation and audio
response. Cloud detail controls fine structure, Band contrast adjusts latitude
bands, Cloud drift controls differential atmospheric advection, and Atmosphere
adjusts limb haze without exposing a solid surface. Brightness sets exposure.
Webb-inspired is the default palette; Pale aqua, Cool blue, and Neutral survey
are subtle artistic grades. Audio Off, Gentle, and Expressive use the shared
audio source and strength setting to gently brighten clouds and haze, without
changing geometry, the fixed camera, lighting direction, or star positions.

The static background reuses the existing shared NASA Milky Way and catalog-star
texture. No additional Uranus texture allocation is required. See
[shared sky attribution](../assets/space/ATTRIBUTION.md).

Native diagnostic captures support `--scene uranus` and the existing parameter,
audio, and start-time flags. `--uranus-probe` selects ordinary rendering (0),
unlit cloud albedo (1), silhouette (2), or fixed illumination (3). These probes
are capture diagnostics and do not add library settings.
