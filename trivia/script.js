// Game state
let score = 0
let totalAnswered = 0
const answeredQuestions = new Set()

// Correct answers
const correctAnswers = {
  1: 3, // Vengaboys
  2: 1, // Mars
  3: 2, // Canberra
  4: 1, // Gold
  5: "nicholas sparks",
  6: "1912",
}

const totalQuestions = 6

// Initialize the game
document.addEventListener("DOMContentLoaded", () => {
  setupEventListeners()
  updateScoreDisplay()
})

function setupEventListeners() {
  // Multiple choice questions
  document.querySelectorAll(".option-btn").forEach((btn) => {
    btn.addEventListener("click", handleMultipleChoice)
  })

  // Free response questions
  document.querySelectorAll(".check-btn").forEach((btn) => {
    btn.addEventListener("click", handleFreeResponse)
  })

  // Reset button
  document.getElementById("reset-btn").addEventListener("click", resetGame)

  // Enter key for text inputs
  document.querySelectorAll(".text-input").forEach((input) => {
    input.addEventListener("keypress", function (e) {
      if (e.key === "Enter") {
        const questionId = this.id.split("-")[1]
        const checkBtn = document.querySelector(`[data-question-id="${questionId}"]`)
        if (checkBtn && !checkBtn.disabled) {
          checkBtn.click()
        }
      }
    })
  })
}

function handleMultipleChoice(e) {
  const button = e.currentTarget
  const questionCard = button.closest(".question-card")
  const questionId = Number.parseInt(questionCard.dataset.questionId)
  const selectedOption = Number.parseInt(button.dataset.option)
  const correctOption = correctAnswers[questionId]

  if (answeredQuestions.has(questionId)) return

  const isCorrect = selectedOption === correctOption

  // Disable all options for this question
  const allOptions = questionCard.querySelectorAll(".option-btn")
  allOptions.forEach((opt) => {
    opt.disabled = true
    if (Number.parseInt(opt.dataset.option) === selectedOption) {
      opt.classList.add(isCorrect ? "correct" : "incorrect")
      if (isCorrect) {
        opt.innerHTML += ' <span style="margin-left: auto; color: #16a34a;">✓</span>'
      } else {
        opt.innerHTML += ' <span style="margin-left: auto; color: #dc2626;">✗</span>'
      }
    }
  })

  // Show feedback
  showFeedback(questionId, isCorrect)

  // Update score
  answeredQuestions.add(questionId)
  totalAnswered++
  if (isCorrect) {
    score++
  }

  updateScoreDisplay()
  checkGameComplete()
}

function handleFreeResponse(e) {
  const button = e.currentTarget
  const questionId = Number.parseInt(button.dataset.questionId)
  const input = document.getElementById(`input-${questionId}`)
  const userAnswer = input.value.trim().toLowerCase()
  const correctAnswer = correctAnswers[questionId].toLowerCase()

  if (!userAnswer || answeredQuestions.has(questionId)) return

  const isCorrect = userAnswer === correctAnswer

  // Disable input and button
  input.disabled = true
  button.disabled = true

  // Show feedback
  showFeedback(questionId, isCorrect)

  // Update score
  answeredQuestions.add(questionId)
  totalAnswered++
  if (isCorrect) {
    score++
  }

  updateScoreDisplay()
  checkGameComplete()
}

function showFeedback(questionId, isCorrect) {
  const feedback = document.getElementById(`feedback-${questionId}`)
  feedback.textContent = isCorrect ? "Correct! 🎉" : "Incorrect. Try again!"
  feedback.className = `feedback show ${isCorrect ? "correct" : "incorrect"}`
}

function updateScoreDisplay() {
  document.getElementById("current-score").textContent = score
  document.getElementById("total-questions").textContent = totalQuestions
}

function checkGameComplete() {
  if (totalAnswered === totalQuestions) {
    showFinalScore()
  }
}

function showFinalScore() {
  const finalScoreDiv = document.getElementById("final-score")
  const finalScoreDisplay = document.getElementById("final-score-display")
  const encouragement = document.getElementById("encouragement")

  finalScoreDisplay.textContent = `${score}/${totalQuestions}`

  let message
  if (score === totalQuestions) {
    message = "Perfect score! 🎉"
  } else if (score >= totalQuestions * 0.8) {
    message = "Great job! 👏"
  } else if (score >= totalQuestions * 0.6) {
    message = "Good effort! 👍"
  } else {
    message = "Keep practicing! 💪"
  }

  encouragement.textContent = message
  finalScoreDiv.style.display = "block"

  // Smooth scroll to final score
  finalScoreDiv.scrollIntoView({ behavior: "smooth" })
}

function resetGame() {
  // Reset game state
  score = 0
  totalAnswered = 0
  answeredQuestions.clear()

  // Reset multiple choice questions
  document.querySelectorAll(".option-btn").forEach((btn) => {
    btn.disabled = false
    btn.classList.remove("correct", "incorrect")
    // Remove check/X marks
    const spans = btn.querySelectorAll("span:not(.option-letter)")
    spans.forEach((span) => span.remove())
  })

  // Reset free response questions
  document.querySelectorAll(".text-input").forEach((input) => {
    input.value = ""
    input.disabled = false
  })

  document.querySelectorAll(".check-btn").forEach((btn) => {
    btn.disabled = false
  })

  // Hide all feedback
  document.querySelectorAll(".feedback").forEach((feedback) => {
    feedback.classList.remove("show", "correct", "incorrect")
  })

  // Hide final score
  document.getElementById("final-score").style.display = "none"

  // Update score display
  updateScoreDisplay()

  // Scroll to top
  window.scrollTo({ top: 0, behavior: "smooth" })
}
