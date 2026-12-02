## Changing the Tilemap
https://github.com/user-attachments/assets/4ba4a341-c7dc-4ffa-9c8c-92951e3b3156
<p align="Center">
  November 30, 2026 — I wasn't happy with the tilemap's shade of blue, so I changed it up a bit.
</p>

## Encountering Player-Character Bugs
https://github.com/user-attachments/assets/fb9124f7-c6f5-4a9d-9392-fc5af8dcef74
<p align="Center">
  November 30, 2026 — I was trying to fix Veryn's offset sprite, and the moment I thought the battle was over, the sprite disappeared! (Note: Sorry for the terrible quality!)
</p>

## Figuring Out the Bug
https://github.com/user-attachments/assets/fe98233d-ad84-4741-8902-1caf9aa3c149
<p align="Center">
  November 30, 2026 — The clarity I got from taking a nap allowed me to figure out the actual issue: Veryn's sprite was hidden under the tilemap.
</p>

## Fixing the Bug
https://github.com/user-attachments/assets/379b3068-012e-45c4-95c1-31a9bf55a132
<p align="Center">
  November 30, 2026 — I pretty much just drew the tilemap before Veryn in the code, and it worked! I retroactively learned that this was due to the graphics backend working with the <b>painter's algorithm</b>, which is basically just a priority-based sorting method for rendering graphics.
</p>
