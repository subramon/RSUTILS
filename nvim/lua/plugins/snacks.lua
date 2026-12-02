-- Add a picker by adding a line: <key>, what which-key shows, snacks picker name
local pickers = {
  { "<leader>fb", "Buffers", "buffers" },
  { "<leader><leader>", "Buffers", "buffers" },
  { "<leader>fd", "Diagnostics", "diagnostics" },
  { "<leader>ff", "Find files", "files" },
  { "<leader>fg", "Grep", "grep" },
  { "<leader>/", "Grep", "grep" },
  { "<leader>fh", "Help tags", "help" },
  { "<leader>fH", "Highlights", "highlights" },
  { "<leader>fp", "All pickers", "pickers" },
  { "<leader>fq", "Quickfix list", "qflist" },
  { "<leader>fr", "Recent files", "recent" },
  { "<leader>fs", "Buffer symbols", "lsp_symbols" },
  { "<leader>fw", "Grep word", "grep_word" },
}

local keys = {
  {
    "<leader>fe",
    function()
      Snacks.explorer()
    end,
    desc = "File Explorer",
  },
}
for _, picker in ipairs(pickers) do
  local name = picker[3]
  keys[#keys + 1] = {
    picker[1],
    function()
      Snacks.picker[name]()
    end,
    desc = picker[2],
  }
end

return {
  {
    "folke/snacks.nvim",
    priority = 1000,
    lazy = false,
    opts = {
      explorer = { enabled = true },
    },
    -- snacks installs no keymaps for the explorer or the pickers
    keys = keys,
  },
}
