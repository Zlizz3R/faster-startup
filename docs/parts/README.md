# The parts, one by one

Faster Startup is a set of small, separate things. Each has a page here in plain words, and nearly all have a file of their own in the source and a switch, so a port can take just one of them. MIT license: keep the notice, that is all.

| Part | Saves | Good for |
|---|---|---|
| [Film with the logos](logo-film.md) | **14.6 s** | every port that still shows it |
| [Camera flight](camera-flight.md) | **6.9 s**, with the two pauses **10.2 s** | every port |
| [Shader file from memory](shaders-from-memory.md) | **5.1 s** | every port |
| [Two pauses](two-pauses.md) | **3.3 s** | every port, together with the camera flight |
| [Account screen](account-screen.md) | the time you take to press the button, and about **2 s** before it | every port |
| [NVIDIA's profiles read once](nvidia-profiles.md) | **2.3 s** | ports that load DLSS or Streamline |
| [Memory questions remembered](memory-questions.md) | **5.3 s** on larp-more-better | larp-more-better, and players with ExtendedShops |
| [List of threads](thread-list.md) | **4.0 s** | VISE only: ports can leave it out |
| [Shorter naps](short-naps.md) | **0.8 s** | every port |
| [Cores for the game](cores-for-the-game.md) | too little to measure here | ports that make pipelines on every core |
| [Driver's shader cache on the side](driver-cache.md) | too little to measure here | VODKA and its relatives |
| [Quicker search](quick-search.md) | too little to measure here | every port |
| [Shaders stay in memory](shaders-stay-in-memory.md) | too little to measure here | VODKA and its relatives |
| [A rare crash while loading](loading-picture-values.md) | no time, but a crash | every port that starts quickly |

**How it was measured** (30 December 2026, Ryzen 9 9950X3D, RTX 5090, fast SSD): one start with everything on and one with each single part switched off, in turn, three rounds, on vodka-continued 1.1.3 unless it says otherwise. The seconds say how much longer the start takes without that part.

They do not simply add up: some parts work at the same time as others, and what is too little to measure on this PC can be more on a slower one.
