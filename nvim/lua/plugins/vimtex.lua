return {
  {
    "lervag/vimtex",
    lazy = false,
    init = function()
      vim.g.vimtex_view_method = "zathura" -- Optional: sudo apt install zathura
      vim.g.vimtex_quickfix_mode = 2 -- Automatically open error list on compile failure
    end,
  },
}
