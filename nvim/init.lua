-- ============================================================================
-- Neovim init.lua - Optimized Systems Development Configuration
-- ============================================================================

-- Leader keys must be set before any <leader> mapping and before lazy.nvim loads
vim.g.mapleader = " "
vim.g.maplocalleader = " "

-- ============================================================================
-- Options
-- ============================================================================
local opt = vim.opt

opt.autowrite = true -- Enable auto write
opt.clipboard = "unnamedplus" -- Sync with system clipboard
opt.completeopt = "menu,menuone,noselect"
opt.conceallevel = 2 -- Hide markup for certain filetypes
opt.confirm = true -- Confirm to save changes before exiting modified buffer
opt.cursorline = true -- Enable highlighting of the current line
opt.expandtab = true -- Use spaces instead of tabs
opt.shiftwidth = 4 -- Number of spaces to use for each step of (auto)indent
opt.tabstop = 4 -- Number of spaces that a <Tab> in the file counts for
opt.softtabstop = 4
opt.smartindent = true -- Insert indents automatically
opt.formatoptions = "jcroqlnt" -- Tcqj formatting options
opt.grepformat = "%f:%l:%c:%m"
opt.grepprg = "rg --vimgrep"
opt.hlsearch = true -- Highlight matched searches
opt.ignorecase = true -- Ignore case
opt.smartcase = true -- Don't ignore case with capitals
opt.mouse = "a" -- Enable mouse support
opt.number = true -- Print line number
opt.relativenumber = true -- Relative line numbers
opt.pumblend = 10 -- Popup blend
opt.pumheight = 10 -- Maximum number of items in a popup menu
opt.scrolloff = 8 -- Lines of context
opt.sidescrolloff = 8 -- Columns of context
opt.sessionoptions = { "buffers", "curdir", "folds", "help", "tabpages", "winsize", "terminal", "localoptions" }
opt.shiftround = true -- Round indent
opt.signcolumn = "yes" -- Always show signcolumn
opt.splitbelow = true -- Put new windows below current
opt.splitright = true -- Put new windows right of current
opt.termguicolors = true -- True color support
opt.timeoutlen = 300 -- Lower timeoutlen for faster keymap mapped sequences
opt.undofile = true -- Enable persistent undo
opt.undolevels = 10000
opt.updatetime = 200 -- Save trigger and cursor hold
opt.wildmode = "longest:full,full" -- Command-line completion mode
opt.wrap = false -- Disable line wrap by default
opt.fillchars = {
  foldopen = "",
  foldclose = "",
  fold = "-",
  -- foldsep = ' ',
  eob = " ", -- Don't show ~ at end of buffer
  diff = "╱", -- Nicer delete lines in DiffView
}

-- ============================================================================
-- Autocommands
-- ============================================================================
local function augroup(name)
  return vim.api.nvim_create_augroup("lazyvim_" .. name, { clear = true })
end

-- Check if file changed when its focus is regained
vim.api.nvim_create_autocmd({ "FocusGained", "TermClose", "TermLeave" }, {
  group = augroup("checktime"),
  command = "checktime",
})

-- Highlight on yank
vim.api.nvim_create_autocmd("TextYankPost", {
  group = augroup("highlight_yank"),
  callback = function()
    vim.highlight.on_yank()
  end,
})

-- Resize splits if window got resized safely across all tabs
vim.api.nvim_create_autocmd({ "VimResized" }, {
  group = augroup("resize_splits"),
  callback = function()
    for _, tab in ipairs(vim.api.nvim_list_tabpages()) do
      local win = vim.api.nvim_tabpage_get_win(tab)
      vim.api.nvim_win_call(win, function()
        vim.cmd("wincmd =")
      end)
    end
  end,
})

-- Reopen a file at the position you left it
vim.api.nvim_create_autocmd("BufReadPost", {
  desc = "Open file at the last position it was edited earlier",
  group = augroup("remember_position"),
  callback = function(ev)
    -- Git reuses one message file per repo, so a restored mark lands inside the
    -- comment block instead of at the top of the message you are about to write.
    for comp in (vim.fs.dirname(vim.api.nvim_buf_get_name(ev.buf)) or ""):gmatch("[^/]+") do
      if comp:sub(-4) == ".git" then
        return
      end
    end

    local mark = vim.api.nvim_buf_get_mark(ev.buf, '"')
    if mark[1] > 1 and mark[1] <= vim.api.nvim_buf_line_count(ev.buf) then
      vim.api.nvim_win_set_cursor(0, mark)
      vim.cmd("normal! zv")
    end
  end,
})

-- Create missing parent directories when saving
vim.api.nvim_create_autocmd("BufWritePre", {
  group = augroup("mkdir_on_save"),
  callback = function(event)
    if event.match:match("^%w%w+:[\\/][\\/]") then
      return
    end
    vim.fn.mkdir(vim.fn.fnamemodify(vim.uv.fs_realpath(event.match) or event.match, ":p:h"), "p")
  end,
})

-- Format on save with the attached language server. vim.lsp.buf.format is
-- synchronous by default, so the edit lands before the bytes are written.
-- It notifies on every call when no server matches, hence the client check
-- first: buffers without a formatting server just save. The autoformat flag
-- is toggled by <leader>tf in the keymap section.
local autoformat = true
vim.api.nvim_create_autocmd("BufWritePre", {
  group = augroup("format_on_save"),
  callback = function(args)
    if not autoformat or vim.bo[args.buf].buftype ~= "" then
      return
    end
    if not next(vim.lsp.get_clients({ bufnr = args.buf, method = "textDocument/formatting" })) then
      return
    end
    vim.lsp.buf.format({ bufnr = args.buf, timeout_ms = 2000, async = false })
  end,
})

-- ============================================================================
-- Keymaps
-- ============================================================================
local map = vim.keymap.set

-- Better up/down navigation on wrapped lines
map({ "n", "x" }, "j", "v:count == 0 ? 'gj' : 'j'", { expr = true, silent = true })
map({ "n", "x" }, "k", "v:count == 0 ? 'gk' : 'k'", { expr = true, silent = true })

-- Window management
map("n", "<C-h>", "<C-w>h", { desc = "Go to left window" })
map("n", "<C-j>", "<C-w>j", { desc = "Go to lower window" })
map("n", "<C-k>", "<C-w>k", { desc = "Go to upper window" })
map("n", "<C-l>", "<C-w>l", { desc = "Go to right window" })

-- Clear search with <esc>
map({ "i", "n" }, "<esc>", "<cmd>noh<cr><esc>", { desc = "Escape and clear search highlight" })

-- Save file
map({ "i", "x", "n", "s" }, "<C-s>", "<cmd>w<cr><esc>", { desc = "Save file" })

-- Better indenting in visual mode
map("v", "<", "<gv")
map("v", ">", ">gv")

-- Diagnostic navigation
map("n", "[d", vim.diagnostic.goto_prev, { desc = "Previous diagnostic" })
map("n", "]d", vim.diagnostic.goto_next, { desc = "Next diagnostic" })

-- Diagnostics on/off for this buffer. is_enabled is the source of truth rather
-- than a flag of my own, so it stays correct if something else flips them.
-- Drop the bufnr filters to make the toggle global instead of per buffer.
map("n", "<leader>td", function()
  vim.diagnostic.enable(not vim.diagnostic.is_enabled({ bufnr = 0 }), { bufnr = 0 })
  vim.notify(("diagnostics %s in this buffer"):format(vim.diagnostic.is_enabled({ bufnr = 0 }) and "on" or "off"))
end, { desc = "Toggle diagnostics" })

-- Format the whole buffer, or just the selection in visual mode, since
-- vim.lsp.buf.format reads the visual range itself. It blocks until the server
-- answers, up to timeout_ms, which is the behaviour you want from a keypress.
map({ "n", "v" }, "<leader>cf", function()
  vim.lsp.buf.format({ timeout_ms = 5000 })
end, { desc = "Format" })

-- Flip the autoformat flag the format_on_save autocmd reads.
map("n", "<leader>tf", function()
  autoformat = not autoformat
  vim.notify(("format on save %s"):format(autoformat and "on" or "off"))
end, { desc = "Format on save" })

-- for optional dictironary for auto-complete
-- Load custom dictionary words
vim.opt.dictionary:append(vim.fn.stdpath("config") .. "/dict/c_macros.txt")
-- Optional: include dictionary words in standard <C-n> / <C-p> keyword completion
vim.opt.complete:append("k")

--[==[
-- START trying to fix auto complete 
-- ============================================================================
-- Custom Macro Completion Setup
-- ============================================================================
local c_macros = {
  { word = "cBYE",                  menu = "[Macro]" },
  { word = "fclose_if_non_null",    menu = "[Macro]" },
  { word = "free_if_non_null",      menu = "[Macro]" },
  { word = "go_BYE",                menu = "[Macro]" },
  { word = "mcr_alloc_null_str",    menu = "[Macro]" },
  { word = "mcr_rs_munmap",         menu = "[Macro]" },
  { word = "return_if_fopen_failed",  menu = "[Macro]" },
  { word = "return_if_malloc_failed", menu = "[Macro]" },
  { word = "return_if_null_str",      menu = "[Macro]" },
  { word = "return_if_I_am_the_boss", menu = "[Macro]" },
}

function _G.MacroComplete(findstart, base)
  if findstart == 1 then
    -- Find the start of the current word under the cursor
    local line = vim.api.nvim_get_current_line()
    local col = vim.api.nvim_win_get_cursor(0)[2]
    local start = col
    while start > 0 and line:sub(start, start):match("[%w_]") do
      start = start - 1
    end
    return start
  else
    -- Match typed prefix against c_macros list
    local matches = {}
    for _, item in ipairs(c_macros) do
      if item.word:find("^" .. vim.pesc(base)) then
        table.insert(matches, item)
      end
    end
    return matches
  end
end

-- Set the completion function to user-defined completion
vim.opt.completefunc = "v:lua.MacroComplete"

-- Bind <C-Space> in Insert mode to instantly trigger your custom macro list
vim.keymap.set("i", "<C-Space>", "<C-x><C-u>", { desc = "Trigger C macro completions" })
-- STOP  trying to fix uato complete 

--]==]
vim.api.nvim_create_autocmd("FileType", {
  pattern = "*",
  callback = function()
    vim.opt_local.textwidth = 80
    vim.opt_local.formatoptions:append("t")
  end,
})

-- Bind Alt+q / Esc+q to wrap paragraph without moving the cursor
vim.keymap.set("n", "<M-q>", "gwap", { desc = "Format paragraph (keep cursor)" })

-- remember to sudo apt install xclip
-- The simplest way to enable system clipboard support in Neovim is to add the clipboard option to your Neovim configuration file and install a system clipboard provider if you are on Linux
vim.opt.clipboard = "unnamedplus"

-- ============================================================================
-- Clipboard over SSH (OSC 52)
-- ============================================================================
if vim.env.SSH_TTY then
  vim.g.clipboard = {
    name = "OSC 52",
    copy = {
      ["+"] = require("vim.ui.clipboard.osc52").copy("+"),
      ["*"] = require("vim.ui.clipboard.osc52").copy("*"),
    },
    paste = {
      ["+"] = require("vim.ui.clipboard.osc52").paste("+"),
      ["*"] = require("vim.ui.clipboard.osc52").paste("*"),
    },
  }
end

-- Colors and plugins. Everything above is plain editor state, so plugin configs
-- can layer on top of it.
require("config.lazy")
vim.cmd.colorscheme("tokyonight")

-- Ensure Neovim displays inline diagnostic text and underlines
vim.diagnostic.config({
  virtual_text = true,
  underline = true,
  signs = true,
  update_in_insert = false,
})
