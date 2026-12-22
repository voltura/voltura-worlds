(() => {
  'use strict';
  const scenes = {
    aurora: ['01', 'Aurora', 'Ribbons of light. A quieter kind of energy.'],
    orbit: ['02', 'Orbit', 'Take the long way around.'],
    smoke: ['03', 'Smoke', 'Colour in motion. Never quite the same.'],
    bloom: ['04', 'Bloom', 'Soft folds. Slowly unfolding.'],
    silk: ['05', 'Silk', 'Translucent ribbons. Colour flowing through colour.'],
    eclipse: ['06', 'Eclipse', 'A quiet sun. A slowly shifting corona.'],
    lattice: ['07', 'Lattice', 'An open sculpture. A new angle in every turn.'],
    drift: ['08', 'Drift', 'Small lights. Gentle currents.'],
    contour: ['09', 'Contour', 'Imaginary landscapes. Lines that keep moving.'],
    plastic_metal: ['10', 'Plastic metal', 'Liquid forms. Reflections in motion.'],
    ripples: ['11', 'Ripples', 'Drops meet. Clouds drift. A quieter moment by the water.'],
    mercury: ['12', 'Mercury', 'Sunlit craters. A world of extremes.'],
    venus: ['13', 'Venus', 'Golden clouds. A hidden world.'],
    earth: ['14', 'Earth', 'Blue oceans. Clouds in motion. Home.'],
    mars: ['15', 'Mars', 'Red deserts. A different horizon.'],
    jupiter: ['16', 'Jupiter', 'Cloud belts. A storm that keeps turning.'],
    saturn: ['17', 'Saturn', 'Golden light. Rings full of detail.'],
    uranus: ['18', 'Uranus', 'A bright polar cap and delicate rings, inspired by Webb’s infrared view.'],
    neptune: ['19', 'Neptune', 'Blue winds. White clouds. A distant storm.'],
    moon: ['20', 'Moon', 'Cratered light. A tour of the near and far sides.'],
    pluto: ['21', 'Pluto', 'A bright heart. At the edge of the familiar.'],
    sun: ['22', 'Sun', 'Ultraviolet light. Plasma in motion.'],
    forest_water: ['23', 'Forest Water', 'Woodland reflections. Ripples beneath drifting leaves.'],
    tropical_paradise: ['24', 'Tropical Paradise', 'Jungle shade. Falling water. A turquoise escape.'],
    tropical_island: ['25', 'Tropical Island', 'A sunlit beach. Turquoise waves. Palms in the breeze.'],
    solar_system_journey: ['26', 'Solar System Journey', 'One continuous journey. Eleven celestial bodies. Discover each on arrival.'],
    swedish_christmas: ['27', 'Swedish Christmas', 'Snow glitters outside the cottage. Enable Follow local time in the app to sync the lighting with your Windows clock.']
  };
  const revision = '0.7.0';
  const video = document.querySelector('#world-video');
  const toggle = document.querySelector('#play-toggle');
  const cinema = document.querySelector('.cinema');
  let wantsMotion = true;
  let inView = false;
  let selected = 'earth';
  const syncButton = () => {
    const label = video.error ? 'Retry animation' : video.paused ? 'Play animation' : 'Pause animation';
    toggle.textContent = label + (video.paused ? ' ▷' : ' Ⅱ');
    toggle.setAttribute('aria-label', label);
  };
  const play = () => { if (wantsMotion && inView && !document.hidden) video.play().catch(syncButton); };
  video.addEventListener('play', syncButton);
  video.addEventListener('pause', syncButton);
  video.addEventListener('error', syncButton);
  toggle.addEventListener('click', () => {
    wantsMotion = !!video.error || video.paused;
    if (wantsMotion) { if (video.error) video.load(); play(); } else video.pause();
  });
  const tiles = [...document.querySelectorAll('[data-world]')];
  const filters = document.querySelector('.scene-filters');
  const nature = new Set(['aurora','forest_water','tropical_island','tropical_paradise','swedish_christmas']);
  const space = new Set(['orbit','mercury','venus','earth','mars','jupiter','saturn','uranus','neptune','moon','pluto','sun','solar_system_journey']);
  const groupOf = key => nature.has(key) ? 'nature' : space.has(key) ? 'space' : 'abstract';
  filters.hidden = false;
  filters.querySelectorAll('button').forEach(filter => {
    filter.addEventListener('click', () => {
      const group = filter.dataset.group;
      filters.querySelectorAll('button').forEach(item => item.setAttribute('aria-pressed',String(item === filter)));
      tiles.forEach(tile => { tile.hidden = group !== 'all' && groupOf(tile.dataset.world) !== group; });
      if (group !== 'all' && groupOf(selected) !== group) tiles.find(tile => !tile.hidden)?.click();
    });
  });
  tiles.forEach(button => {
    button.addEventListener('click', () => {
      const name = button.dataset.world;
      if (name === selected) return;
      selected = name;
      const [number, title, description] = scenes[name];
      document.querySelectorAll('[data-world]').forEach(item => {
        const active = item === button;
        item.classList.toggle('active', active);
        item.setAttribute('aria-pressed', String(active));
      });
      cinema.dataset.scene = name;
      document.querySelector('#scene-number').textContent = `WORLD ${number} / ${Object.keys(scenes).length}`;
      document.querySelector('#scene-title').textContent = title;
      document.querySelector('#scene-description').textContent = description;
      video.pause();
      video.poster = `assets/${name}.jpg?v=${revision}`;
      video.setAttribute('aria-label', `${title}: native animated wallpaper`);
      video.src = `assets/${name}.mp4?v=${revision}`;
      syncButton();
      play();
    });
  });
  const expand = document.querySelector('#fullscreen');
  if (!cinema.requestFullscreen || !document.fullscreenEnabled) expand.hidden = true;
  expand.addEventListener('click', async () => {
    try { if (document.fullscreenElement) await document.exitFullscreen(); else await cinema.requestFullscreen(); } catch { /* The browser may deny fullscreen. */ }
  });
  document.addEventListener('fullscreenchange', () => {
    expand.textContent = document.fullscreenElement ? 'Close ↙' : 'Expand ↗';
    expand.setAttribute('aria-label', document.fullscreenElement ? 'Exit fullscreen' : 'View animation fullscreen');
  });
  document.addEventListener('visibilitychange', () => { if (document.hidden) video.pause(); else play(); });

  new IntersectionObserver(entries => {
    inView = entries[0].isIntersecting;
    if (inView) play(); else video.pause();
  }, { threshold: 0.1 }).observe(cinema);
})();
