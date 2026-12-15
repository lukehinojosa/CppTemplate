"""The window "python tools/android.py unlock" opens, for drawing a Quest's unlock pattern on the computer.

The pattern is only ever in memory, and is forgotten as soon as it's been sent.
"""
import tkinter as tk

ZOOM = 1.6  # How much bigger than on the headset
MARGIN = 60
DOT = 11
REACH = 30  # How near a dot the mouse has to come
FEWEST_DOTS = 4
BACKGROUND, PLAIN, USED, TEXT = "#1c2026", "#7d8794", "#4da3ff", "#e8ebef"
HELP = "Draw your pattern, then press Unlock"


class UnlockWindow:
    """dots has each dot's place on the headset by (row, column). send takes the chosen ones and says if it unlocked."""

    def __init__(self, dots, send):
        self.dots, self.send = dots, send
        self.pattern, self.is_unlocked = [], False
        left, top = min(x for x, _ in dots.values()), min(y for _, y in dots.values())
        self.places = {dot: (MARGIN + (x - left) * ZOOM, MARGIN + (y - top) * ZOOM) for dot, (x, y) in dots.items()}

        self.root = tk.Tk()
        self.root.title("Unlock the Quest")
        self.root.configure(background=BACKGROUND)
        self.root.resizable(False, False)
        width = max(x for x, _ in self.places.values()) + MARGIN
        height = max(y for _, y in self.places.values()) + MARGIN
        self.canvas = tk.Canvas(self.root, width=width, height=height, background=BACKGROUND, highlightthickness=0)
        self.canvas.pack()
        self.message = tk.Label(self.root, text=HELP, background=BACKGROUND, foreground=TEXT, wraplength=width - 20, height=3)
        self.message.pack()
        buttons = tk.Frame(self.root, background=BACKGROUND)
        buttons.pack(pady=(0, 16))
        tk.Button(buttons, text="Clear", width=10, command=self.clear).pack(side="left", padx=6)
        self.unlock_button = tk.Button(buttons, text="Unlock", width=10, command=self.unlock)
        self.unlock_button.pack(side="left", padx=6)
        self.canvas.bind("<Button-1>", self.press)
        self.canvas.bind("<B1-Motion>", self.drag)
        self.canvas.bind("<ButtonRelease-1>", lambda _: self.draw())
        self.draw()

    def clear(self):
        self.pattern = []
        self.message.configure(text=HELP)
        self.draw()

    def press(self, event):
        self.pattern = []  # As on the headset, every stroke starts over
        self.drag(event)

    def drag(self, event):
        for dot, (x, y) in self.places.items():
            if dot not in self.pattern and (event.x - x) ** 2 + (event.y - y) ** 2 < REACH ** 2:
                self.add(dot)
                break
        self.draw((event.x, event.y))

    def add(self, dot):
        # The headset puts in the middle dot of a row when a line goes straight across it
        if self.pattern and self.pattern[-1][0] == dot[0] and abs(self.pattern[-1][1] - dot[1]) == 2:
            middle = (dot[0], 2)
            if middle in self.dots and middle not in self.pattern:
                self.pattern.append(middle)
        self.pattern.append(dot)

    def draw(self, mouse=None):
        self.canvas.delete("all")
        line = [self.places[dot] for dot in self.pattern] + ([mouse] if mouse and self.pattern else [])
        if len(line) > 1:
            self.canvas.create_line(*line, fill=USED, width=5, capstyle="round", joinstyle="round")
        for dot, (x, y) in self.places.items():
            self.canvas.create_oval(x - DOT, y - DOT, x + DOT, y + DOT, width=0, fill=USED if dot in self.pattern else PLAIN)
        self.unlock_button.configure(state="normal" if len(self.pattern) >= FEWEST_DOTS else "disabled")

    def unlock(self):
        pattern, self.pattern = self.pattern, []
        self.message.configure(text="Drawing it on the headset...")
        self.draw()
        self.root.update()
        self.is_unlocked = self.send(pattern)
        if self.is_unlocked:
            self.root.destroy()
            return
        self.message.configure(text="Still locked. Be sure of the pattern before trying again: after several wrong ones the headset refuses more for a while.")

    def show(self):
        """Stays open until the headset is unlocked or the window is closed. Says whether it was unlocked."""
        self.root.lift()
        self.root.mainloop()
        return self.is_unlocked
