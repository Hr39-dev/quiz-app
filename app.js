(() => {
  const $ = (id) => document.getElementById(id);
  const screens = ["setup", "quiz", "result"];
  let difficulty = "Easy", questions = [], index = 0, selected = null, correct = 0;
  const NAME_KEY = "codequest.playerName";
  const savedName = localStorage.getItem(NAME_KEY);
  if (savedName) {
    $("playerName").value = savedName;
    $("nameHint").textContent = `Welcome back, ${savedName}! Your name is saved on this browser.`;
  }
  const shuffle = (items) => {
    const a = [...items];
    for (let i = a.length - 1; i > 0; i--) {
      const j = Math.floor(Math.random() * (i + 1));
      [a[i], a[j]] = [a[j], a[i]];
    }
    return a;
  };
  function show(screen) {
    screens.forEach(id => $(id).classList.toggle("hidden", id !== screen));
    window.scrollTo({top: 0, behavior: "smooth"});
  }
  document.querySelectorAll(".level").forEach(btn => btn.addEventListener("click", () => {
    document.querySelectorAll(".level").forEach(b => b.classList.remove("active"));
    btn.classList.add("active"); difficulty = btn.dataset.level;
  }));
  function start() {
    const playerName = $("playerName").value.trim();
    if (!playerName) {
      $("playerName").setCustomValidity("Please enter your name to continue.");
      $("playerName").reportValidity();
      $("playerName").focus();
      return;
    }
    $("playerName").setCustomValidity("");
    localStorage.setItem(NAME_KEY, playerName);
    $("nameHint").textContent = `Welcome back, ${playerName}! Your name is saved on this browser.`;
    const count = Number($("questionCount").value);
    questions = shuffle(window.QUIZ_QUESTIONS.filter(q => q.difficulty === difficulty)).slice(0, count);
    index = 0; correct = 0; selected = null;
    $("quizLevel").textContent = difficulty + " level";
    $("quizPlayerName").textContent = `Player: ${$("playerName").value.trim()}`;
    $("totalNumber").textContent = questions.length;
    show("quiz"); renderQuestion();
  }
  function renderQuestion() {
    const q = questions[index]; selected = null;
    $("currentNumber").textContent = String(index + 1).padStart(2, "0");
    $("answeredText").textContent = `Question ${index + 1} of ${questions.length}`;
    $("progressBar").style.width = `${(index / questions.length) * 100}%`;
    $("levelPill").textContent = difficulty.toUpperCase();
    $("questionText").textContent = q.question;
    $("options").replaceChildren();
    q.options.forEach((option, i) => {
      const button = document.createElement("button");
      button.className = "option";
      const key = document.createElement("span"); key.className = "option-key"; key.textContent = String.fromCharCode(65 + i);
      const label = document.createElement("span"); label.textContent = option;
      button.append(key, label);
      button.addEventListener("click", () => {
        selected = i;
        document.querySelectorAll(".option").forEach(el => el.classList.remove("selected"));
        button.classList.add("selected");
        $("nextBtn").disabled = false;
        $("nextBtn").innerHTML = index === questions.length - 1 ? 'Finish challenge <span>✓</span>' : 'Next question <span>→</span>';
      });
      $("options").append(button);
    });
    $("nextBtn").disabled = true;
    $("nextBtn").innerHTML = index === questions.length - 1 ? 'Finish challenge <span>✓</span>' : 'Next question <span>→</span>';
  }
  function finish() {
    const total = questions.length, wrong = total - correct, pct = Math.round(correct / total * 100);
    $("resultPlayerName").textContent = `Well played, ${$("playerName").value.trim()}!`;
    $("percentage").textContent = pct + "%";
    $("correctCount").textContent = correct;
    $("wrongCount").textContent = wrong;
    $("totalCount").textContent = total;
    $("scoreRing").style.background = `conic-gradient(var(--cyan) ${pct * 3.6}deg,#29394d 0deg)`;
    $("resultTitle").textContent = pct >= 85 ? "Excellent work!" : pct >= 65 ? "Nicely done." : pct >= 40 ? "Good effort." : "Keep building.";
    $("resultMessage").textContent = pct >= 85 ? "You have a strong grasp of this level. Keep challenging yourself." : pct >= 65 ? "A solid attempt. Review the topics you found tricky and go again." : pct >= 40 ? "You are making progress. A little more practice will make a difference." : "Every attempt is a step forward. Revisit the fundamentals and try again.";
    show("result");
  }
  $("playerName").addEventListener("input", () => $("playerName").setCustomValidity(""));
  $("changeNameBtn").addEventListener("click", () => {
    $("playerName").focus();
    $("playerName").select();
  });
  $("startBtn").addEventListener("click", start);
  $("nextBtn").addEventListener("click", () => {
    if (selected === null) return;
    if (selected === questions[index].answer) correct++;
    index++;
    if (index >= questions.length) finish(); else renderQuestion();
  });
  $("retryBtn").addEventListener("click", start);
  $("homeBtn").addEventListener("click", () => show("setup"));
})();