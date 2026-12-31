defmodule PhilomenaMedia.Analyzers.Png do
  @moduledoc false

  alias PhilomenaMedia.Analyzers.Analyzer
  alias PhilomenaMedia.Analyzers.Result

  @behaviour Analyzer

  @spec analyze(Path.t()) :: Result.t()
  def analyze(file) do
    with {:ok, stats} <- Analyzer.mediastat(file, :mediastat) do
      {:ok,
       %Result{
         extension: "png",
         mime_type: "image/png",
         animated?: stats.animated?,
         duration: stats.duration,
         dimensions: stats.dimensions,
         video_format: "png",
         audio_format: nil,
         subtitle_format: nil
       }}
    end
  end
end
