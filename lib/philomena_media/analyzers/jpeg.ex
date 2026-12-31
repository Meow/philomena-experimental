defmodule PhilomenaMedia.Analyzers.Jpeg do
  @moduledoc false

  alias PhilomenaMedia.Analyzers.Analyzer
  alias PhilomenaMedia.Analyzers.Result

  @behaviour Analyzer

  @spec analyze(Path.t()) :: {:ok, Result.t()} | :error
  def analyze(file) do
    with {:ok, stats} <- Analyzer.mediastat(file, :mediastat) do
      {:ok,
       %Result{
         extension: "jpg",
         mime_type: "image/jpeg",
         animated?: false,
         duration: stats.duration,
         dimensions: stats.dimensions,
         video_format: "jpeg",
         audio_format: nil,
         subtitle_format: nil
       }}
    end
  end
end
