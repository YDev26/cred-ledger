@echo off
rem Open the generated offline guide relative to this script, from any working directory.
rem This does not regenerate or verify it; run generate-guide.mjs when sources change.
start "" "%~dp0..\..\docs\guide\index.html"
