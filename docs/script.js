(() => {
  // Mobile navigation toggle
  const navToggle = document.querySelector(".nav-toggle");
  const nav = document.querySelector("#primary-nav");
  if (navToggle && nav) {
    navToggle.addEventListener("click", () => {
      const isOpen = nav.classList.toggle("open");
      navToggle.setAttribute("aria-expanded", String(isOpen));
    });
    nav.querySelectorAll("a").forEach((link) => {
      link.addEventListener("click", () => {
        nav.classList.remove("open");
        navToggle.setAttribute("aria-expanded", "false");
      });
    });
  }

  // Copy-to-clipboard buttons
  document.querySelectorAll(".copy-btn").forEach((btn) => {
    btn.addEventListener("click", async () => {
      const text = btn.getAttribute("data-copy") || "";
      try {
        await navigator.clipboard.writeText(text);
        const prev = btn.textContent;
        btn.textContent = "Copied!";
        setTimeout(() => {
          btn.textContent = prev;
        }, 1500);
      } catch {
        btn.textContent = "Failed";
      }
    });
  });

  // Interactive 8x8 bitboard explorer (ranks 8 -> 1, files a -> h)
  const grid = document.getElementById("bitboard-grid");
  const sqOut = document.getElementById("bb-sq");
  const maskOut = document.getElementById("bb-mask");
  if (!grid || !sqOut || !maskOut) return;

  const files = "abcdefgh";
  let activeSq = 28; // e4

  function formatMask(sq) {
    const mask = 1n << BigInt(sq);
    return "0x" + mask.toString(16).toUpperCase().padStart(16, "0") + "ULL";
  }

  function selectSquare(sq) {
    activeSq = sq;
    const file = files[sq % 8];
    const rank = Math.floor(sq / 8) + 1;
    sqOut.textContent = `${file}${rank} (${sq})`;
    maskOut.textContent = formatMask(sq);

    grid.querySelectorAll(".bb-cell").forEach((cell) => {
      const isSelected = Number(cell.dataset.sq) === activeSq;
      cell.classList.toggle("active", isSelected);
      cell.setAttribute("aria-pressed", String(isSelected));
    });
  }

  for (let rank = 7; rank >= 0; rank--) {
    for (let file = 0; file < 8; file++) {
      const sq = rank * 8 + file;
      const cell = document.createElement("button");
      cell.type = "button";
      cell.className = `bb-cell ${(rank + file) % 2 === 0 ? "dark" : "light"}`;
      cell.dataset.sq = String(sq);
      cell.textContent = `${files[file]}${rank + 1}`;
      cell.setAttribute("aria-label", `Square ${files[file]}${rank + 1}, bit ${sq}`);
      cell.addEventListener("click", () => selectSquare(sq));
      grid.appendChild(cell);
    }
  }

  selectSquare(activeSq);
})();
