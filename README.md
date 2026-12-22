# K.O.N.T.Y.R.

## 🎮 Gameplay Demonstration

[![K.O.N.T.Y.R. Gameplay](https://img.youtube.com/vi/zf0U6KXoShE/hqdefault.jpg)](https://youtu.be/zf0U6KXoShE)

[Watch Gameplay Demo on YouTube](https://youtu.be/zf0U6KXoShE)

---

First-person sci-fi horror prototype by Yaroslav Ihnatiev · Unreal Engine 5.7 · C++ and Blueprints

A laboratory archive sends the player into a contaminated zone to recover a document. The flashlight helps the player see in the dark, but shining it at the enemy changes how the pursuit unfolds.

## Follow the flashlight encounter

1. [Player character](Source/KONTYR/KontyrCharacter.cpp) handles the flashlight and player movement.
2. [Enemy character](Source/KONTYR/EnemyCharacter.cpp) handles a flashlight hit. A 1.5-second blind gives the player a chance to escape.
3. When the blind ends, the enemy clears its blackboard flag and switches to chase speed. A second timer restores patrol speed after six seconds.

## Other systems to explore

| System | Entry point | What to look for |
| --- | --- | --- |
| Quest progression | [Archive terminal](Source/KONTYR/ArchiveTerminal.cpp) | The terminal changes its prompt as the player accepts the mission, searches for the document and returns to the archive. |
| Interactions | [Interaction interface](Source/KONTYR/Interactable.h) | A shared contract for interacting with actors and requesting prompt text. |
| Persistence | [Save subsystem](Source/KONTYR/KontyrSaveSubsystem.cpp) | Saving to disk, restoring player state and tracking document and trigger IDs. |
| Camera movement | [Head bob component](Source/KONTYR/HeadBobComponent.cpp) | How the component updates camera motion during play. |

## Repository scope

This is a source snapshot for code review. The playable project also uses private maps, Blueprint assets, animation, audio and configuration. This repository cannot be built or played on its own.
