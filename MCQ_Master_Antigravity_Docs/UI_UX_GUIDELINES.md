# UI / UX Guidelines — MCQ Master

## 1. Approved visual direction

The user's uploaded dashboard screenshot is the primary design reference. Recreate its visual language for MCQ Master rather than using a generic admin template.

### Visual characteristics to reproduce

- Soft lavender, lilac, and pink gradient background.
- Large translucent glass-style application surface.
- White or near-white translucent cards with subtle borders.
- Rounded corners and soft shadows.
- Purple/violet typography for key numbers and highlights.
- Pill-shaped navigation and segmented controls.
- Dark/black selected navigation pill and high-priority action buttons.
- A left-side information rail and a larger central content area.
- Gentle, polished transitions and hover feedback.
- Clear spacing and a calm, premium education-product feel.

### Suggested starting palette

These are design tokens to tune during UI implementation, not fixed pixel-perfect requirements:

| Token | Suggested value | Use |
|---|---|---|
| Canvas lavender | `#E9E3FF` | Background base |
| Soft lilac | `#CFC2FF` | Gradient stop |
| Soft pink | `#F4B8EC` | Gradient stop |
| Deep violet | `#8656E8` | Main accent |
| Pale violet | `#B9A0F5` | Secondary accent |
| Ink | `#17151D` | Main text / selected control |
| Muted text | `#858092` | Secondary text |
| Glass white | `#FFFFFF` with opacity | Cards and panels |
| Border white | `#FFFFFF` with low opacity | Glass outlines |

Use readable contrast. Do not sacrifice text clarity for glass effects.

## 2. Layout adaptation

The reference image shows:
- Brand/logo at top left.
- Pill navigation across the top.
- Profile/notification controls at top right.
- Left rail with compact information cards.
- Main welcome heading and summary metric cards.
- A large activity chart and a right-side performance card.

Adapt this structure to MCQ Master:
- Top bar: MCQ Master logo/name, role-aware navigation, notifications if useful, profile menu.
- Left rail: quick actions, upcoming exams, recent activity, or exam status.
- Main area: role-specific dashboard content.
- Cards: exam counts, student counts, active exams, completion statistics, average score, and recent results.
- Charts must use real values from the application; do not display fabricated analytics as if they were real.

## 3. Admin screens

Required screens:
1. Admin login.
2. Admin dashboard.
3. Student management.
4. Question bank.
5. Add/edit question.
6. Examination management.
7. Exam builder / manual question selection.
8. Examination settings.
9. Results and result details.
10. Leaderboard.
11. Admin profile / change password.

The exam builder must make manual question selection clear. Admin should be able to browse/search the question bank, select exact questions, review the selected list, and save the exam. Include a clear control for question-order shuffling; do not imply that the system chooses random questions.

## 4. Student screens

Required screens:
1. Student registration.
2. Student login.
3. Student dashboard.
4. Available exams.
5. Exam details / instructions.
6. Waiting queue status.
7. Exam-taking screen.
8. Result summary.
9. Exam history.
10. Leaderboard.
11. Student profile.

## 5. Examination-taking screen

Prioritize focus and readability over decorative effects:
- Show exam title and question position.
- Show a visible countdown timer.
- Show question text and answer options.
- Show previous/next controls.
- Show answered/unanswered state.
- Show undo control when answer history is available.
- Show submit action with confirmation.
- At zero time, disable further changes and automatically submit.
- Do not let animations delay or block timer behavior.

## 6. Components

Create reusable QML components, for example:
- `GlassCard`
- `GradientBackground`
- `TopNavigation`
- `SidebarPanel`
- `StatCard`
- `PrimaryButton`
- `SecondaryButton`
- `QuestionOption`
- `QuestionNavigator`
- `CountdownTimer`
- `EmptyState`
- `ConfirmationDialog`

Avoid repeating styling in every page.

## 7. Motion and responsiveness

- Use subtle opacity/position transitions.
- Keep hover and pressed states consistent.
- Avoid excessive blur, glow, or continuous animation.
- Keep layouts usable at common desktop resolutions.
- Use responsive anchors/layouts rather than fixed coordinates for the entire interface.
- Respect system font scaling where possible.
- Keep the exam screen especially stable and distraction-free.

## 8. Brand content

Use the product name **MCQ Master**. Do not retain unrelated sample branding, names, course names, student counts, dates, grades, or chart values from the reference screenshot. Use real application data, sensible empty states, or clearly marked sample/demo data during development.
