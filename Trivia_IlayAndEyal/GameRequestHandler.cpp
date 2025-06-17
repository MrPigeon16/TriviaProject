#include "GameRequestHandler.h"

GameRequestHandler::GameRequestHandler(RequestHandlerFactory& requestHandlerFactory, GameManager& gameManager, LoggedUser user, Game& game) :
	m_handlerFactory(requestHandlerFactory), m_gameManager(gameManager), m_user(user), m_game(game)
{
}

GameRequestHandler::~GameRequestHandler()
{
}

bool GameRequestHandler::isRequestRelevant(RequestInfo req) const
{
	int code = req.messageCode;
	//need to add checks waiting for codes
	if (code == LEAVE_GAME_REQUEST_CODE || code == GET_QUESTION_REQUEST_CODE || code == SUBMIT_ANSWER_REQUEST_CODE || code == GET_GAME_RESULT_REQUEST_CODE || code == PLAYER_FINISHED_CODE ) 
	{
		return true;
	}
	return false;
}

RequestResult GameRequestHandler::handleRequest(RequestInfo info)
{
	int code = info.messageCode;
	switch (code)
	{
	case LEAVE_GAME_REQUEST_CODE:
		return leaveGame(info);
	case GET_QUESTION_REQUEST_CODE:
		return getQuestion(info);
	case SUBMIT_ANSWER_REQUEST_CODE:
		return submitAnswer(info);
	case GET_GAME_RESULT_REQUEST_CODE:
		return getGameResult(info);
	case PLAYER_FINISHED_CODE:
		return playerFinished(info);

	default:
		cout << "GameRequestHandler::handleRequest bad code" << endl;
		return RequestResult();
	}
}

RequestResult GameRequestHandler::getQuestion(RequestInfo info)
{
	RequestResult reqRes;
	GetQuestionResponse getQuestionRes;

	Question q = m_game.getQuestionForUser(m_user);
	//if correct answer id = -1 then there are no more questions left and we return 0
	if (q.getCorrectAnswerId() == -1)
	{
		getQuestionRes.status = 0;
		return reqRes;
	}
	getQuestionRes.question = q.getQuestion();
	getQuestionRes.status = 1;

	map<unsigned int, string> m;
	int i = 0;
	for (string question : q.getPossibleAnswers())
	{
		m[i] = question;
		i++;
	}
	getQuestionRes.answers = m;

	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(getQuestionRes);
	reqRes.newNextHandler = m_handlerFactory.createGameRequestHandler(m_user, m_game);
	return reqRes;
	
}


RequestResult GameRequestHandler::submitAnswer(RequestInfo info)
{
	
	RequestResult reqRes;
	SubmitAnswersResponse submitAnswersRes;

	SubmitAnswerRequest submitAnswerReq = JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(info.messageContenct);

	m_game.submitAnswer(m_user, submitAnswerReq.answerId, submitAnswerReq.avgAnsTime);

	//i think it want the current question correct id but im not sure
	submitAnswersRes.correctAnswer = m_game.getUserGameData(m_user).currentQuestion.getCorrectAnswerId();
	submitAnswersRes.status = 1;

	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(submitAnswersRes);
	reqRes.newNextHandler = m_handlerFactory.createGameRequestHandler(m_user, m_game);
	return reqRes;
}


RequestResult GameRequestHandler::getGameResult(RequestInfo info)
{
	RequestResult reqRes;
	GetGameResultResponse getGameResultRes;

	Question q = m_game.getQuestionForUser(m_user);
	//if correct answer id != -1 then there are still questions left and the  game hasnt ended and we return 0
	if (q.getCorrectAnswerId() != -1 || !(m_game.hasEveryPlayerFinished()))
	{
		getGameResultRes.status = 0;
		return reqRes;
	}

	vector<PlayerResults> results;
	int i = 0;
	for (auto& it : m_game.getGameData())
	{
		PlayerResults playerRes;
		playerRes.username = it.first.getUsername();
		playerRes.avgAnswerTime = it.second.avgAnswerTime;
		playerRes.correctAnswerCount = it.second.correctAnswerCount;
		playerRes.wrongAnswerCount = it.second.wrongAnswerCount;
		results.push_back(playerRes);
	}

	getGameResultRes.results = results;
	getGameResultRes.status = 1;
	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(getGameResultRes);
	reqRes.newNextHandler = m_handlerFactory.createGameRequestHandler(m_user, m_game);
	return reqRes;
}

RequestResult GameRequestHandler::leaveGame(RequestInfo info)
{
	RequestResult reqRes;
	LeaveGameResponse leaveGameRes;

	m_gameManager.submitGameStatsToDB(m_game, m_user);
	m_game.removePlayer(m_user);
	if (m_game.getGameData().size() == 0)
	{
		m_gameManager.deleteGame(m_game.getGameId());
	}

	leaveGameRes.status = 1;

	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(leaveGameRes);
	reqRes.newNextHandler = m_handlerFactory.creatMenuRequestHandler(m_user);
	return reqRes;
}

RequestResult GameRequestHandler::playerFinished(RequestInfo info)
{
	RequestResult reqRes;
	PlayerFinishedResponse playerFinishedRes;

	m_game.playerFinished(m_user);
	playerFinishedRes.status = 1;

	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(playerFinishedRes);
	reqRes.newNextHandler = m_handlerFactory.createGameRequestHandler(m_user, m_game);
	return reqRes;
}
