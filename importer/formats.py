"""Maps each chunk tag to its reader."""
from . import collision, frontend, graphics, model, sound, track

READERS = {
    "ANIM": graphics.read_animation,
    "BOBJ": frontend.read_background_objects,
    "BPAL": graphics.read_palette_patch,
    "CAMP": frontend.read_map_points,
    "COLL": collision.read_collision,
    "CRED": frontend.read_credits,
    "DUPL": sound.read_duplicates,
    "EPAL": graphics.read_palette,
    "FMAK": graphics.read_sprite_ids,
    "IPOS": graphics.read_sprites,
    "MARK": graphics.read_sprite_ids,
    "OBJT": model.read_model,
    "PAGE": graphics.read_page,
    "PALE": graphics.read_palette,
    "PSHD": model.read_model,
    "SAMP": sound.read_sample,
    "SELS": bytes,  # the game stores its address and never reads it
    "SHAD": model.read_model,
    "SHET": track.read_track,
}
