## Summary
<!-- Briefly describe what this PR changes and why. -->

## Checklist
- [ ] Source disks and images remain strictly read-only, and same-drive overwrite protection stays enabled by default.
- [ ] `core/package.blood` stays pure Blood (`caps: [.Fs]`) with zero FFI dependencies.
- [ ] No personal disk images, credentials, or hardcoded host paths added.
- [ ] Unit tests added/updated (synthetic `MemFs` fixtures) where applicable.
- [ ] `blood check`, `blood lint`, and `blood test --all-reaching` pass.
- [ ] UI changes keep `ui.lint_layout` and WCAG Light `ui.lint_contrast` (`4.5:1` / `3.0:1`) at zero findings.
