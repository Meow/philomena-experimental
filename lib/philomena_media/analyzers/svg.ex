defmodule PhilomenaMedia.Analyzers.Svg do
  @moduledoc false

  alias PhilomenaMedia.Analyzers.Analyzer
  alias PhilomenaMedia.Analyzers.Result

  @behaviour Analyzer

  @spec analyze(Path.t()) :: Result.t()
  def analyze(file) do
    with {:ok, stats} <- Analyzer.mediastat(file, :svgstat) do
      {:ok,
       %Result{
         extension: "svg",
         mime_type: "image/svg+xml",
         animated?: false,
         duration: 0.0,
         dimensions: stats.dimensions,
         video_format: "svg",
         audio_format: nil,
         subtitle_format: nil
       }}
    end
  end
end
