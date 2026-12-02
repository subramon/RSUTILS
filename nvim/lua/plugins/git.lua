return {
  {
    "NeogitOrg/neogit",
    opts = {},
    keys = {
      { "<leader>n", "<cmd>Neogit<cr>", desc = "Neogit" },
    },
  },
  {
    "dlyongemallo/diffview-plus.nvim",
    opts = {

      hooks = {
        diff_buf_win_enter = function(bufnr, winid, _)
          -- Turn off cursor line for diffview windows because of BG conflict
          -- setting gross underline:
          -- https://github.com/neovim/neovim/issues/9800
          vim.wo[winid].culopt = "number"
        end,
      },
    },
  },
}
