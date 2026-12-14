#ifndef FILE_DIALOG_H
#define FILE_DIALOG_H

#include <atomic>
#include <functional>
#include <mutex>
#include <string>
#include <vector>

#include <SDL3/SDL_dialog.h>

#include "gameObject.h"
class FileDialog : public GameObject
{
public:
	using Callback = std::function<void(std::string)>;

private:
	std::string lastPath;
	std::string selectedPath;
	std::mutex pathMutex;
	std::atomic<bool> ready{ false };
	Callback callback;

	std::vector<SDL_DialogFileFilter> filters;

	static void dialogCallback(void* userdata, const char* const* fileList, int filter);

public:
	FileDialog(GameState* game, std::string basePath = "");
	void addFilter(const char* name, const char* pattern);
	void saveFile(Callback cb);
	void openFile(Callback cb);
	void render() const override;
	bool update(float delta) override;
};

#endif // FILE_DIALOG_H
